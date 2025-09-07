#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned long long* items;
    size_t length;
    size_t capacity;
} DA_LongLong;

#define da_append(da, n) do {\
    if (da.length >= da.capacity) {\
        size_t newSize;\
        if (da.capacity == 0) newSize = 256;\
        else newSize = 2*da.capacity;\
        da.items = realloc(da.items, newSize*sizeof(*da.items));\
        da.capacity = newSize;\
    }\
    da.items[da.length++] = n;\
} while(0)

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }
    unsigned long long num = strtoull(argv[1], NULL, 10);
    unsigned long long product = num;

    // prime factorization
    DA_LongLong primes = {0};
    DA_LongLong powers = {0};
    unsigned long long sqrtn = (unsigned long long)sqrtl(num) + 1;
    if (product % 2L == 0) {
        da_append(primes, 2L);
        da_append(powers, 0L);
    }
    while (product % 2L == 0) {
        powers.items[powers.length - 1]++;
        product /= 2L;
    }
    for (unsigned long long i = 3; i <= sqrtn && product > 1; i += 2L) {
        if (product % i == 0) {
            da_append(primes, i);
            da_append(powers, 0L);
        }
        while (product % i == 0) {
            powers.items[powers.length - 1]++;
            product /= i;
        }
    }
    if (num % product == 0 && product != 1L){
        da_append(primes, product);
        da_append(powers, 1L);
    }
    
    printf("%llu =\n  1\n", num);
    for (int i = 0; i < primes.length; i++) {
        printf("* %llu ^ %llu\n", primes.items[i], powers.items[i]);
    }

    free(primes.items);
    free(powers.items);
    return 0;
}