#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <math.h>

extern void imgCvtGrayInttoFloat(int height, int width, uint8_t* intImage, float* floatImage);

void cConvert(int height, int width, uint8_t* intImage, float* floatImage) {
    int totalPixels = height * width;
    for (int i = 0; i < totalPixels; i++) {
        floatImage[i] = (float)intImage[i] / 255.0f;
    }
}

int checkCorrectness(int totalPixels, float* asmOutput, float* cOutput) {
    for (int i = 0; i < totalPixels; i++) {
        if (fabs(asmOutput[i] - cOutput[i]) > 0.0001f) {
            return 0;
        }
    }
    return 1;
}

void printBorder() {
    printf("************************************************************\n");
}

void printHeader(const char* title) {
    printBorder();
    printf("* %-56s *\n", title);
    printBorder();
}

int main() {
    int height, width;

    printHeader("GRAYSCALE IMAGE CONVERTER (UINT8 TO FLOAT)");
    printf("* Enter height and width: ");
    scanf("%d %d", &height, &width);

    int totalPixels = height * width;
    uint8_t* intImage = (uint8_t*)malloc(totalPixels * sizeof(uint8_t));
    float* asmFloatImage = (float*)malloc(totalPixels * sizeof(float));
    float* cFloatImage = (float*)malloc(totalPixels * sizeof(float));

    printf("* Enter %d integer pixel values (0-255):\n", totalPixels);
    for (int i = 0; i < totalPixels; i++) {
        int tempVal;
        scanf("%d", &tempVal);
        intImage[i] = (uint8_t)tempVal;
    }

    imgCvtGrayInttoFloat(height, width, intImage, asmFloatImage);
    cConvert(height, width, intImage, cFloatImage);

    printf("\n");
    printHeader("OUTPUT SINGLE FLOAT PIXEL VALUES");
    for (int i = 0; i < height; i++) {
        printf("* ");
        for (int j = 0; j < width; j++) {
            printf("%.2f ", asmFloatImage[i * width + j]);
        }
        printf("\n");
    }
    printBorder();

    if (checkCorrectness(totalPixels, asmFloatImage, cFloatImage)) {
        printf("* Correctness Check: PASSED!                               *\n");
    } else {
        printf("* Correctness Check: FAILED!                               *\n");
    }
    printBorder();

    free(intImage);
    free(asmFloatImage);
    free(cFloatImage);

    printf("\n");
    printHeader("PERFORMANCE BENCHMARK (30 RUNS AVERAGE)");
    srand((unsigned int)time(NULL));

    int testSizes[3] = {10, 100, 1000};
    int numRuns = 30;

    for (int s = 0; s < 3; s++) {
        int dim = testSizes[s];
        int benchPixels = dim * dim;

        uint8_t* benchInt = (uint8_t*)malloc(benchPixels * sizeof(uint8_t));
        float* benchAsmFloat = (float*)malloc(benchPixels * sizeof(float));
        float* benchCFloat = (float*)malloc(benchPixels * sizeof(float));

        for (int i = 0; i < benchPixels; i++) {
            benchInt[i] = (uint8_t)(rand() % 256);
        }

        double totalTimeMs = 0.0;

        for (int run = 0; run < numRuns; run++) {
            clock_t startTime = clock();
            imgCvtGrayInttoFloat(dim, dim, benchInt, benchAsmFloat);
            clock_t endTime = clock();

            double elapsedMs = ((double)(endTime - startTime) / CLOCKS_PER_SEC) * 1000.0;
            totalTimeMs += elapsedMs;
        }

        double averageTimeMs = totalTimeMs / numRuns;
        cConvert(dim, dim, benchInt, benchCFloat);
        int isValid = checkCorrectness(benchPixels, benchAsmFloat, benchCFloat);

        printf("* Size: %-4dx%-4d | Avg: %.6f ms | Check: %-6s *\n",
               dim, dim, averageTimeMs, isValid ? "PASSED" : "FAILED");

        free(benchInt);
        free(benchAsmFloat);
        free(benchCFloat);
    }

    printBorder();

    return 0;
}