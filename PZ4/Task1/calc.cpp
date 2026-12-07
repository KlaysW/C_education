#include "calc.h"

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double divide(double a, double b) { return a / b; }
int mod(int a, int b) { return a % b; }

double power(double base, int exp) {
    if (exp == 0) return 1.0;
    if (exp < 0) return 1.0 / power(base, -exp);
    return base * power(base, exp - 1);
}

unsigned long long factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

int bitAnd(int a, int b) { return a & b; }
int bitOr(int a, int b) { return a | b; }
int bitXor(int a, int b) { return a ^ b; }
int bitNot(int a) { return ~a; }
int shiftLeft(int a, int shift) { return a << shift; }
int shiftRight(int a, int shift) { return a >> shift; }