import serial
from collections import deque
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from test_fft import analyze_tremor

# --- setup ---
ser = serial.Serial('/dev/cu.usbmodem101', 115200)  # current port

buf_x = deque(maxlen=300)
buf_y = deque(maxlen=300)
buf_z = deque(maxlen=300)

buf_mag = deque(maxlen=300) # holds deque of total amount of acceleration, in all directions

sample_rate = 100

# read line -> parse -> buffer -> draw
def parse_line(line):
    try:
        parts = line.split(',')
        xVal = float(parts[1])
        yVal = float(parts[2])
        zVal = float(parts[3])
        return xVal, yVal, zVal
    except (ValueError, IndexError):
        return None

fig, ax_plot = plt.subplots()
line_x, = ax_plot.plot([], [], label='ax')
line_y, = ax_plot.plot([], [], label='ay')
line_z, = ax_plot.plot([], [], label='az')
ax_plot.set_ylim(-2, 2)
ax_plot.set_xlim(0, 100)
ax_plot.legend()

# --- the callback ---
def update(frame):
    while ser.in_waiting:
        raw = ser.readline().decode(errors='replace').strip()
        result = parse_line(raw)
        if result is not None:
            x, y, z = result
            buf_x.append(x)
            buf_y.append(y)
            buf_z.append(z)

            mag = (x**2 + y**2 + z**2) ** 0.5
            buf_mag.append(mag)
        
    line_x.set_data(range(len(buf_x)), buf_x)
    line_y.set_data(range(len(buf_y)), buf_y)
    line_z.set_data(range(len(buf_z)), buf_z)

    # Only print tremor piece on screen once per second using this if-statement
    if frame % 20 == 0 and len(buf_mag) >= 100:
        tremor_hz, strength = analyze_tremor(list(buf_mag), sample_rate)
        if tremor_hz is None:
            print(f"No significant motion detected (strength: {strength:.1f})")
        else:
            if 8 <= tremor_hz <= 12:
                label = "physiological range"
            elif 4 <= tremor_hz <= 6:
                label = "possible Parkinsonian range"
            elif 4 <= tremor_hz <= 9:
                label = "possible essential tremor range"
            else:
                label = "outside typical tremor bands"
            print(f"Tremor frequency: {tremor_hz:.2f} Hz ({strength:.1f})")
        
    return line_x, line_y, line_z

ani = FuncAnimation(fig, update, interval=50, blit=True)
plt.show()


