# Tremor Quantifier
 
Wearable IMU-based device that measures hand tremor frequency in real time.
 
**Stack:** Arduino (C firmware, MPU-6050 over I2C, 100Hz sampling) → Python (serial parsing, live plot, FFT analysis).
 
**Status:** in progress. Firmware streams live 3-axis acceleration; host app plots it and computes dominant tremor frequency via FFT. Validated ~7-8Hz readings on real tremor test, matching physiological range.
 
More details coming soon.
 
