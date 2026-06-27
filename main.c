#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// I originally thought it would be clever to use a dynamic array.
// If you think about it, even if we had 256 unique primes, then the
// smallest number constructed `primorial(256)` would have ~690 digits.
// This is not a feasible input for this algorithm. It's also not ULL.
// Additionally, number of unique prime factors grows log(log(n)).

// typedef struct {
//     unsigned long long* items;
//     size_t length;
//     size_t capacity;
// } DA_LongLong;

// #define da_append(da, n) do {\
//     if (da.length >= da.capacity) {\
//         size_t newSize;\
//         if (da.capacity == 0) newSize = 256;\
//         else newSize = 2*da.capacity;\
//         da.items = realloc(da.items, newSize*sizeof(*da.items));\
//         da.capacity = newSize;\
//     }\
//     da.items[da.length++] = n;\
// } while(0)

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }
    unsigned long long num = strtoull(argv[1], NULL, 10);
    unsigned long long product = num;

    // prime factorization
    unsigned long long primes[256] = {0};
    unsigned long long powers[256] = {0};
    int num_primes = 0;
    unsigned long long sqrtn = (unsigned long long)sqrtl(num) + 1;
    if (product % 2ULL == 0) {
        primes[num_primes] = 2ULL;
        powers[num_primes] = 0ULL;
        num_primes++;
    }
    while (product % 2ULL == 0) {
        powers[num_primes - 1]++;
        product /= 2L;
    }
    for (unsigned long long i = 3ULL; i <= sqrtn && product > 1ULL; i += 2ULL) {
        if (product % i == 0) {
            primes[num_primes] = i;
            powers[num_primes] = 0ULL;
            num_primes++;
        }
        while (product % i == 0) {
            powers[num_primes - 1]++;
            product /= i;
        }
    }
    if (num % product == 0 && product != 1ULL){
        primes[num_primes] = product;
        powers[num_primes] = 1ULL;
        num_primes++;
    }
    
    printf("%llu =\n  1\n", num);
    for (int i = 0; i < num_primes; i++) {
        printf("* %llu ^ %llu\n", primes[i], powers[i]);
    }

    return 0;
}