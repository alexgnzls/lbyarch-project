# x86-to-C Interface Programming Project: Grayscale Image Converter (`uint8` to `float`)

**Group Members:**
1. Gonzales, Alexandra
2. Salao, Queenie

---

## Project Overview
This project implements a grayscale image representation converter that maps 8-bit unsigned integer pixel values (`0` to `255`) into single-precision floating-point values (`0.0` to `1.0`) using the formula:

f = i / 255.0

* **C (`main.c`):** Handles user input, dynamic memory allocation, output formatting, correctness verification against a C reference function, and execution benchmarking.
* **x86-64 Assembly (`imgCvtGrayInttoFloat.asm`):** Performs the core pixel conversion using scalar SIMD registers (`XMM0`, `XMM1`) and scalar floating-point instructions (`MOVSS`, `CVTSI2SS`, `DIVSS`).

---

## Compilation and Execution
Ensure you have **NASM** and **GCC (MinGW-w64)** installed on Windows (64-bit):

```bash
# Assemble the x86-64 file
nasm -f win64 imgCvtGrayInttoFloat.asm -o imgCvtGrayInttoFloat.obj

# Compile and link with the C main program
gcc -Wall -O2 main.c imgCvtGrayInttoFloat.obj -o converter.exe

# Run the program
./converter.exe
