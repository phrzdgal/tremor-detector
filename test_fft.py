# -- Definition of analyze_tremor function using FFT - FFT re-expresses raw data in a 
# form where frequency is directly readable. 

import numpy as np

# manufacturing fake test signal - produces 128 numbers that trace out a perfect, 
# clean, 7-times-per-second oscillation:
# sample_rate = 20
# duration = 6.4
# t = np.linspace(0, duration, int(sample_rate * duration), endpoint=False)
# fake_signal = np.sin(2 * np.pi * 7 * t)  # a pure 7Hz sine wave

# function declaration of analyze_tremor which outputs a single number - the dominant 
# frequency in Hz
# takes a chunk of past motion readings, mathematically checks every possible
# oscillation speed for how strongly it's present, ignores the "not oscillating at all"
# case, finds whichever real speed was strongest, and reports that speed's value in Hz -
# which, fed real tremor data, is the humber a clinician wants: how fast is the hand actually
# shaking
def analyze_tremor(data, sample_rate):
    magnitudes = np.abs(np.fft.rfft(data))  # how long is each wiggle-speed?
    freqs = np.fft.rfftfreq(len(data), d=1/sample_rate)  # computes division for every slot and hands back list (Hz)
    peak_index = np.argmax(magnitudes[1:]) + 1  # finding loudest slot, skipping slot 0
    peak_strength = magnitudes[peak_index]

    if peak_strength < 2.0:
        return None, peak_strength
    
    dominant_hz = freqs[peak_index]
    return dominant_hz, peak_strength

# result = analyze_tremor(fake_signal, sample_rate)
# print(f"Detected frequency: {result} Hz")