#include "functions.h"

static int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int prime_count(int a, int b) {
    int count = 0;
    for (int i = a; i <= b; i++) {
        if (is_prime(i)) count++;
    }
    return count;
}

float pi(int k) {
    float sum = 0.0f;
    float sign = 1.0f;
    for (int i = 0; i < k; i++) {
        sum += sign / (2.0f * i + 1.0f);
        sign = -sign;
    }
    return 4.0f * sum;
}
