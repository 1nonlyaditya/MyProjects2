#include <stdio.h>
#include <math.h>

#define MAX_SIZE 100

long stack[MAX_SIZE];
int top = -1;

void push(long item) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow: Cannot push more elements.\n");
        return;
    }
    stack[++top] = item;
}

long pop() {
    if (top < 0) {
        printf("Stack Underflow: No elements to pop.\n");
        return -1;
    }
    return stack[top--];
}

int isEmpty() {
    return top == -1;
}

void convertIntegerPart(long num) {
    if (num == 0) {
        push(0);
    } else {
        while (num > 0) {
            long remainder = num % 2;
            push(remainder);
            num = num / 2;
        }
    }
}

void convertFractionalPart(double fraction, int precision) {
    int count = 0;
    while (fraction > 0 && count < precision) {
        fraction *= 2;
        int bit = (int)fraction;
        printf("%d", bit);
        fraction = fraction - bit;
        count++;
    }
    while (count < precision) {
        printf("0");
        count++;
    }
}

int main() {
    double input;
    printf("Enter a decimal number (e.g., 10.5): ");
    scanf("%lf", &input);
    
    if (input < 0) {
        printf("Error: Please enter a non-negative number.\n");
        return 1;
    }
    
    if (input == 0) {
        printf("Binary representation: 0.0\n");
        return 0;
    }
    
    long integerPart = (long)input;
    double fractionalPart = input - integerPart;
    
    convertIntegerPart(integerPart);
    
    printf("Binary representation: ");
    
    while (!isEmpty()) {
        printf("%ld", pop());
    }

    if (fractionalPart > 0) {
        printf(".");
        int precision = 5;
        convertFractionalPart(fractionalPart, precision);
    } else {
        printf(".0");
    }
    
    printf("\n");
    return 0;
}