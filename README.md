# Spatial Filtering & Edge Detection

A C-based biomedical image processing utility that applies 2D convolution filters to raw medical images (268x324). This project demonstrates both image smoothing and edge detection techniques.

## Key Technologies
* C (Standard Library, Math Library)
* Custom `dip.h` dynamic memory library
* 2D Convolution algorithms

## Methodology
The script implements two distinct spatial filtering techniques:

1. **FIR Mean Filter (Smoothing):** Applies a $3 \times 3$ averaging mask where all weights are equal to $1/9$. This low-pass filter blurs the image, effectively reducing high-frequency noise (e.g., grain in medical scans).
2. **Gradient-based Edge Detection:** Calculates the discrete spatial derivatives using $3 \times 3$ convolution kernels for the X and Y directions. The final edge magnitude is computed using the Euclidean distance formula: $G = \sqrt{G_x^2 + G_y^2}$. The resulting values are clamped to the 8-bit $[0, 255]$ range to produce a highlighted map of anatomical boundaries.
