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

## Compilation and Execution Steps
Ensure you have **NASM** and **GCC (MinGW-w64)** installed on Windows (64-bit), then run the following commands in your terminal:

* Assemble the x86-64 file: 

nasm -f win64 imgCvtGrayInttoFloat.asm -o imgCvtGrayInttoFloat.obj

* Compile and link with the C main program: 

gcc -Wall -O2 main.c imgCvtGrayInttoFloat.obj -o converter.exe

* Run the program: 

./converter.exe

---

## Program Output and Analysis

<img width="793" height="417" alt="Screenshot 2026-12-02 at 4 54 50 PM" src="https://github.com/user-attachments/assets/d75e5e26-af51-4ffa-95a8-3af4180dda10" />

**Execution Time (30-Run Average)**

* 10 x 10 (100 pixels): 0.001967 ms (Correctness Check: PASSED)
* 100 x 100 (10,000 pixels): 0.074533 ms (Correctness Check: PASSED)
* 1000 x 1000 (1,000,000 pixels): 3.312033 ms (Correctness Check: PASSED)

**Performance Analysis**

* As the image gets bigger, the runtime grows along with the number of pixels. Each step up in size has 100 times more pixels than the last (100 to 10,000 to 1,000,000 pixels). Going from (10 x 10) to (100 x 100) increased the average time from 0.001967 ms to 0.074533 ms (about 38 times slower). For the tiny (10 x 10) grid, the time it takes just to start and end the function makes up a big part of the total time. Going from (100 x 100) to (1000 x 1000) increased the average time from 0.074533 ms to 3.312033 ms (about 44 times slower), which shows the actual speed of the loop itself once the image is large.

* In the assembly code, the number 255.0 is loaded into the xmm1 register once before the loop starts. Because it stays in the register, the CPU does not have to read 255.0 from memory 1,000,000 times during the loop. Each loop only needs to run four basic instructions per pixel (movzx, cvtsi2ss, divss, and movss).

* Following the project rules, the assembly code uses scalar floating-point instructions (divss), which means it converts one pixel at a time instead of doing multiple pixels at once. Division also takes the CPU a bit longer to finish than addition or multiplication. Even with those limits, converting 1,000,000 pixels still takes only about 3.31 ms on average.

---

## Source Code Run-Through

**main.c 1st half**


https://github.com/user-attachments/assets/d9ae2c03-c69a-4f7c-84dd-bbd1695b3060


**main.c 2nd half**



https://github.com/user-attachments/assets/6e778a75-bead-4d7b-8c1c-3370bc1cd801



**imgCvtGrayInttoFloat.asm**


https://github.com/user-attachments/assets/0ee50ac9-a731-4bf0-a09d-cd6376566002


---

## Compilation and Execution Run-Through


https://github.com/user-attachments/assets/3d41f1bc-bb90-467d-b42f-558637d5b4e0


---

## Other Test Cases and Results

**1. Boundary Values**

<img width="442" height="351" alt="Screenshot 2026-12-02 at 5 09 49 PM" src="https://github.com/user-attachments/assets/84d82f67-fb92-4aab-92c5-5c5d074526d2" />

---
**2. Single Pixel**

<img width="437" height="327" alt="Screenshot 2026-12-02 at 5 10 03 PM" src="https://github.com/user-attachments/assets/6da4cbf2-aae0-407b-9b19-280d63108599" />

---
**3. Non-Square Matrix**

<img width="442" height="436" alt="Screenshot 2026-12-02 at 5 10 20 PM" src="https://github.com/user-attachments/assets/71352558-9f28-476f-8ed2-89baaeb6ecbf" />

