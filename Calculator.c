#include <stdio.h>
#include <stdlib.h>

// Function prototypes
int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }
int divide(int a, int b) { return b == 0 ? 0 : a / b; }
int modulus(int a, int b) { return b == 0 ? 0 : a % b; }

int main() {
    int choice, a, b;
    while (1) {
        printf("\n===== Simple Calculator =====\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Modulus\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 6) {
            printf("Exiting...\n");
            break;
        }

        printf("Enter two integers: ");
        scanf("%d %d", &a, &b);

        switch (choice) {
            case 1: printf("Result: %d\n", add(a, b)); break;
            case 2: printf("Result: %d\n", subtract(a, b)); break;
            case 3: printf("Result: %d\n", multiply(a, b)); break;
            case 4:
                if (b == 0) printf("Error: Division by zero!\n");
                else printf("Result: %d\n", divide(a, b));
                break;
            case 5:
                if (b == 0) printf("Error: Modulus by zero!\n");
                else printf("Result: %d\n", modulus(a, b));
                break;
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}