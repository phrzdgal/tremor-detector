# Tremor Quantifier

A wearable-prototype motion-sensing device that measures hand tremor frequency in real time, using an IMU, embedded firmware, and live signal processing - built as a portfolio project targeting embedded/firmware roles in medical robotics. 

## What it does

The device reads 3-axis acceleration from an MPU-6050 Imo at 100Hz, streams it from an Arduino to a laptop over serial, live-plots the motion, and runs on FFT to report the dominant frequency of hand movement in Hz. This automates the same assessment a clinician makes by eye when evaluating tremor. 

## Results

Three distinct real-world test conditions, each demonstrating correct behavior:

| Condition | Result |
|---|---|
| **Sensor at rest** | Correctly reports "no significant motion detected" (peak signal strength ~0.2–0.3, below the noise-rejection threshold) |
| **Deliberate slow hand wave** | Correctly reports ~0.5–2 Hz — distinct from tremor, as expected for a large voluntary motion |
| **Sustained rhythmic hand shake** | Converges to a stable **6.7–8.0 Hz** reading with strong signal confidence (strength 20–38), consistent with physiological/essential tremor frequency ranges |
 
The device distinguishes real signal from sensor noise using an empirically-derived magnitude threshold — measured directly by comparing peak FFT strength at rest (~0.2–0.3) against strength during genuine motion (~5–64), rather than assumed from theory.

## How it works

```
MPU-6050 (I2C) → Arduino (C firmware) → Serial (USB) → Python (parsing, FFT, live plot)
```
1. **Firmware** (`firmware/tremor_accel_v01/`) — reads the IMU over I2C via a register-level driver (no libraries), wakes the chip, burst-reads 6 bytes of raw accelerometer data per sample, and streams timestamped CSV over serial at a fixed 100Hz using drift-free `millis()` scheduling (no `delay()` in the main loop). On startup, runs a 1-second calibration routine that averages 100 samples to measure and remove per-axis sensor offset error before entering the main sampling loop.
2. **Host application** (`listen.py`) — reads the serial stream, parses and validates each line defensively (malformed/torn lines and invalid bytes are dropped, not crashed on), buffers the last 3 seconds of samples per axis, live-plots all three axes with matplotlib, computes a 3-axis combined magnitude signal (orientation-independent), and periodically runs an FFT to report the dominant tremor frequency — rejecting low-confidence peaks below the measured noise floor.
3. **FFT analysis** (`test_fft.py`) — a standalone, unit-tested function (`analyze_tremor`) that converts a windowed chunk of motion data into a dominant frequency and peak strength, verified against a synthetic 7Hz test signal before being trusted on real sensor data.

## Design decisions and modifications

- **100Hz sampling, not 20Hz:** clinical tremor frequencies span 4–12 Hz. Correctly resolving up to 12Hz requires sampling above the Nyquist rate. An initial 20Hz version could not reliably resolve the upper half of the physiological range and produced noisy, low-resolution frequency estimates.
- **3-second (300-sample) analysis window:** balances frequency resolution (~0.33 Hz/bin) against responsiveness. A shorter window gives coarser, more rounded frequency estimates; this window was chosen empirically after observing frequency estimates stabilize.
- **3-axis magnitude combining:** rather than analyzing a single axis, acceleration magnitude (√(ax²+ay²+az²)) is computed per sample before FFT analysis, so detection doesn't depend on hand orientation relative to the sensor.
- **Noise threshold:** an FFT on a signal with little real energy (e.g., a stationary sensor) will still return *some* frequency — `argmax` is forced to pick the tallest noise bin, which changes randomly between analyses. A minimum peak-strength threshold, measured empirically from real at-rest vs. in-motion data, prevents the device from reporting a frequency when no real signal is present.
- **Startup calibration:** the MPU-6050 has real, measured per-unit offset error (observed as a constant ~−0.16 on one axis before correction) from manufacturing tolerance and mounting. A one-time boot calibration measures and removes this before any tremor analysis runs.

## Hardware

- Arduino Uno
- GY-521 breakout board (MPU-6050 6-axis IMU) — hand-soldered header pins, connected via I2C (SDA→A4, SCL→A5)
- PCB in-place of Arduino design coming soon

## Software
 
- Firmware: C (Arduino), no external sensor libraries — I2C driver written directly against the MPU-6050 register map
- Host: Python 3, `pyserial`, `numpy` (FFT), `matplotlib` (live plotting)

## Running it

```bash
# Firmware: open firmware/tremor_accel_v01/ in the Arduino IDE, upload to an Uno with the MPU-6050 wired as above
 
# Host application
python3 -m venv venv
source venv/bin/activate
pip install pyserial numpy matplotlib
python listen.py   # update the serial port name at the top of the file first
```

## What's next
- Wearable mounting (glove/strap) for hands-free operation with PCB design
- Automatic per-axis vs combined-magnitude comparison
- Port firmware to STM32 with FreeRTOS for a self-contained, laptop-free instrument
- Binary serial protocol with checksum, replacing plaintext CSV

## Background

Built as the first project in an embedded systems portfolio targeting medical robotics roles. Development included hand-soldering the sensor breakout, diagnosing and isolating a hardware short via signal-path testing, writing the I2C driver directly from the manufacturer's register map, and empirically deriving both the sampling rate and noise-rejection threshold from measured data rather than assumption — with the goal of demonstrating register-level hardware fluency and real debugging methodology, not library-glue competence.
 
