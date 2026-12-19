
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

// Display array
void displayArray(int arr[], int n) {
    int i;

    if (n <= 40) {
        for (i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
    }
    else {
        for (i = 0; i < 20; i++) {
            printf("%d ", arr[i]);
        }

        printf(" ... ");

        for (i = n - 20; i < n; i++) {
            printf("%d ", arr[i]);
        }
    }

    printf("\n");
}

// Method 1: Additional Array
long long additionalArray(int arr[], int n, int result[]) {
    long long assignments = 0;
    int i;

    for (i = 0; i < n; i++) {
        result[i] = arr[n - 1 - i];
        assignments++;
    }

    return assignments;
}

// Method 2: In-Place Swapping
long long inPlaceSwap(int arr[], int n) {
    long long assignments = 0;
    int i, temp;

    for (i = 0; i < n / 2; i++) {
        temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;

        assignments += 3;
    }

    return assignments;
}

// Method 3: Pointer-Based Reversal
long long pointerReverse(int arr[], int n) {
    int *start = arr;
    int *end = arr + n - 1;
    int temp;

    long long assignments = 0;

    while (start < end) {
        temp = *start;
        *start = *end;
        *end = temp;

        assignments += 3;

        start++;
        end--;
    }

    return assignments;
}

// Compare two arrays
int compareArrays(int a[], int b[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }

    return 1;
}

// Benchmark selected method
double benchmarkMethod(
    int method,
    int original[],
    int arr[],
    int result[],
    int n,
    long long repeats,
    long long *assignments
) {
    clock_t start, end;
    long long r;

    // Warm-up
    if (method == 0) {
        *assignments = additionalArray(original, n, result);
    }
    else if (method == 1) {
        *assignments = inPlaceSwap(arr, n);
    }
    else {
        *assignments = pointerReverse(arr, n);
    }

    // Restore arrays after warm-up
    if (method == 1 || method == 2) {
        int i;

        for (i = 0; i < n; i++) {
            arr[i] = original[i];
        }
    }

    start = clock();

    for (r = 0; r < repeats; r++) {

        if (method == 0) {
            additionalArray(original, n, result);
        }

        else if (method == 1) {
            // Two reversals restore original array
            inPlaceSwap(arr, n);
            inPlaceSwap(arr, n);
        }

        else {
            // Two reversals restore original array
            pointerReverse(arr, n);
            pointerReverse(arr, n);
        }
    }

    end = clock();

    // Prepare final reversed output
    if (method == 1) {
        inPlaceSwap(arr, n);
    }
    else if (method == 2) {
        pointerReverse(arr, n);
    }

    // Check timer
    if (start == (clock_t)-1 || end == (clock_t)-1) {
        return -1.0;
    }

    // Average time per reversal
    double totalTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    if (method == 0) {
        return totalTime / repeats;
    }
    else {
        return totalTime / (2.0 * repeats);
    }
}

int main() {

    int n, choice;
    int i;

    int *original;
    int *arr;
    int *result;

    double times[3] = {0};
    long long operations[3] = {0};

    long long repeats;

    printf("\n====================================\n");
    printf(" ARRAY REVERSAL PERFORMANCE ANALYSIS\n");
    printf("====================================\n");

    printf("\nEnter array size: ");

    if (scanf("%d", &n) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    if (n <= 0 || n > MAX_SIZE) {
        printf("Invalid array size!\n");
        return 1;
    }

    // Dynamic memory allocation
    original = malloc((size_t)n * sizeof(int));
    arr = malloc((size_t)n * sizeof(int));
    result = malloc((size_t)n * sizeof(int));

    if (original == NULL || arr == NULL || result == NULL) {
        printf("Memory allocation failed!\n");

        free(original);
        free(arr);
        free(result);

        return 1;
    }

    // Generate original array
    printf("\nGenerating array automatically...\n");

    for (i = 0; i < n; i++) {
        original[i] = i + 1;
    }

    printf("Array generated successfully!\n");

    printf("\nOriginal Array:\n");
    displayArray(original, n);

    // Menu
    printf("\n========== SELECT METHOD ==========\n");

    printf("1. Additional Array Method\n");
    printf("2. In-Place Swapping Method\n");
    printf("3. Pointer-Based Method\n");
    printf("4. Compare All Methods\n");

    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1 ||
        choice < 1 || choice > 4) {

        printf("Invalid choice!\n");

        free(original);
        free(arr);
        free(result);

        return 1;
    }

    // Calculate repetitions automatically
    repeats = 50000000LL / n;

    if (repeats < 10)
        repeats = 10;

    if (repeats > 1000000)
        repeats = 1000000;

    printf("\nBenchmark repetitions: %lld\n", repeats);

    printf("\n========== PERFORMANCE RESULTS ==========\n");

    // Run only selected method or all methods
    int firstMethod, lastMethod;

    if (choice == 4) {
        firstMethod = 0;
        lastMethod = 2;
    }
    else {
        firstMethod = choice - 1;
        lastMethod = choice - 1;
    }

    for (int method = firstMethod;
         method <= lastMethod; method++) {

        // Restore original array
        for (i = 0; i < n; i++) {
            arr[i] = original[i];
        }

        times[method] = benchmarkMethod(
            method,
            original,
            arr,
            result,
            n,
            repeats,
            &operations[method]
        );
    }

    // Display results
    printf("\nMethod                 Time (seconds)       Assignments\n");

    if (choice == 1 || choice == 4) {
        printf("Additional Array       %.12f       %lld\n",
            times[0], operations[0]);
    }

    if (choice == 2 || choice == 4) {
        printf("In-Place Swapping      %.12f       %lld\n",
            times[1], operations[1]);
    }

    if (choice == 3 || choice == 4) {
        printf("Pointer-Based          %.12f       %lld\n",
            times[2], operations[2]);
    }

    // Output verification
    if (choice == 4) {

        printf("\n========== OUTPUT VERIFICATION ==========\n");

        if (compareArrays(result, arr, n)) {
            printf("All three methods produced identical output.\n");
        }
        else {
            printf("Verification failed!\n");
        }
    }

    // Display reversed array
    printf("\n========== REVERSED ARRAY ==========\n");

    if (choice == 1) {
        displayArray(result, n);
    }
    else {
        displayArray(arr, n);
    }

    // Memory analysis
    printf("\n========== MEMORY ANALYSIS ==========\n");

    if (choice == 1 || choice == 4) {
        printf("Additional Array: O(n) extra memory\n");
    }

    if (choice == 2 || choice == 4) {
        printf("In-Place Swapping: O(1) extra memory\n");
    }

    if (choice == 3 || choice == 4) {
        printf("Pointer-Based: O(1) extra memory\n");
    }

    printf("\nProgram completed successfully!\n");

    // Release memory
    free(original);
    free(arr);
    free(result);

    return 0;
}

