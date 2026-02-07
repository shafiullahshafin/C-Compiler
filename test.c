// Comprehensive Test for C Compiler

int g_var = 100;
int g_arr[5];

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int sum_many(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) {
    return a + b + c + d + e + f + g + h + i + j;
}

int main() {
    // 1. Globals
    printf("Globals: %d\n", g_var);
    g_var = 200;
    
    // 2. Arrays
    int arr[3];
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    int local_sum = arr[0] + arr[1] + arr[2];
    printf("Array Sum: %d\n", local_sum);
    
    // Global Array
    g_arr[4] = 50;
    printf("Global Array[4]: %d\n", g_arr[4]);
    
    // 3. Control Flow
    int i = 0;
    while (i < 3) {
        printf("Loop: %d\n", i);
        i = i + 1;
    }
    
    for (int j = 0; j < 3; j = j + 1) {
        if (j == 1) continue;
        printf("For Loop: %d\n", j);
    }
    
    // 4. Functions & Recursion
    int fact5 = factorial(5);
    printf("Factorial(5): %d\n", fact5);
    
    int s = sum_many(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
    printf("Sum Many: %d\n", s);
    
    // 5. Strings & Chars
    char c = 'A';
    printf("Char: %c\n", c);
    
    return 0;
}
