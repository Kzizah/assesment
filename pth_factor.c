#include <stdio.h>

long pthFactor(long n, long p) {
    long i, count = 0;
    for (i = 1; i * i <= n; i++) {
        if (n % i == 0 && ++count == p)
            return i;
    }
    for (i = i - 1; i >= 1; i--) {
        if (n % i == 0 && i != n / i && ++count == p)
            return n / i;
    }
    return 0;
}

int main() {
    long n, p;
    printf("Enter n: ");scanf("%ld", &n);
    printf("Enter p: ");scanf("%ld", &p);
    printf("Result: %ld\n", pthFactor(n, p));
    return 0;
}