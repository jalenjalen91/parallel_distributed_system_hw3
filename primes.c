#include <stdio.h>
#include <math.h>
#include <omp.h>


/**
 * Checks if a given integer is a prime number.
 * @param number The integer to check.
 * @return 1 if the number is prime, 0 otherwise.
 */
int
is_prime(int number)
{
    if (number <= 1) return 0;
    if (number == 2) return 1;
    if (number % 2 == 0) return 0;

    int limit = (int)sqrt((double)number);
    for (int i = 3; i <= limit; i += 2) {
        if (number % i == 0) return 0;
    }
    return 1;
}

void
primes_seq(unsigned int max, unsigned int verb)
{
    for(int i=0; i<max; i++) {
        if(is_prime(i) && verb)
            printf("%d\n", i);
    }
    return;
}

void
primes_par(unsigned int max, unsigned int threads, unsigned int verb)
{
    #pragma omp parallel for num_threads(threads) default(none) shared(max, verb)
    for (int i = 0; i < (int)max; i++) {
        if (is_prime(i)) {
            if (verb) {
                #pragma omp critical
                printf("%d\n", i);
            }
        }
    }
}
