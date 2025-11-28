#include "functions.h"
#include <stdlib.h>
#include <string.h>

int prime_count(int a, int b) {
    if (b < 2) return 0;
    if (a < 2) a = 2;
    
    char *sieve = (char *)malloc(b + 1);
    memset(sieve, 0, b + 1);
    sieve[0] = sieve[1] = 1;
    
    for (int i = 2; i * i <= b; i++) {
        if (!sieve[i]) {
            for (int j = i * i; j <= b; j += i)
                sieve[j] = 1;
        }
    }
    
    int count = 0;
    for (int i = a; i <= b; i++) {
        if (!sieve[i]) count++;
    }
    free(sieve);
    return count;
}

float pi(int k) {
    float product = 1.0f;
    for (int n = 1; n <= k; n++) {
        float t1 = (2.0f * n) / (2.0f * n - 1.0f);
        float t2 = (2.0f * n) / (2.0f * n + 1.0f);
        product *= t1 * t2;
    }
    return 2.0f * product;
}
