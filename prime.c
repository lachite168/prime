#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define DEF_PRIMES 1024

struct Primes {
    int malloced_number;
    int primes_number;
    int *primes;
};

void primes_init(struct Primes *primes){

    primes->malloced_number = DEF_PRIMES;
    primes->primes = (int*)malloc(sizeof(int)*DEF_PRIMES);

    primes->primes_number = 1;
    primes->primes[0] = 2;

    return;
}

void primes_dest(struct Primes *primes){

    free(primes->primes);

    return;
}

void primes_malloc(struct Primes *primes){

    primes->malloced_number *= 2;

    int *tmp_primes;
    tmp_primes = (int*)malloc(sizeof(int)*primes->malloced_number);
    if(tmp_primes == NULL) exit(0);

    memcpy(tmp_primes, primes->primes, sizeof(int)*primes->primes_number);

    free(primes->primes);
    primes->primes = tmp_primes;

    return;
}

void primes_append(struct Primes *primes, int n){

    primes->primes_number++;

    if(primes->primes_number > primes->malloced_number){
        primes_malloc(primes);
    }

    primes->primes[primes->primes_number - 1] = n;

    return;
}

void primes_next(struct Primes *primes){

    bool breaked;
    int n = primes->primes[primes->primes_number - 1] + 1;

    while(true){
        breaked = false;
        for(int i = 0; i < primes->primes_number; i++){
            if(n % primes->primes[i] == 0){
                n++;
                breaked = true;
                break;
            }else if(n < primes->primes[i] * primes->primes[i]){
                primes_append(primes, n);
                return;
            }
        }
        if(!breaked){
            primes_append(primes, n);
            return;
        }
    }
}

void primes_add(struct Primes *primes, int n){

    while(n > primes->primes[primes->primes_number - 1] * primes->primes[primes->primes_number - 1]){
        primes_next(primes);
    }
}

bool primes_in(struct Primes *primes, int n){

    for(int i = 0; i < primes->primes_number; i++){
        if(n == primes->primes[i]){
            return true;
        }
    }
    return false;
}

bool is_prime(struct Primes *primes, int n){

    if(n <= 1) return false;
    if(n <= primes->primes[primes->primes_number - 1]) return primes_in(primes, n);

    primes_add(primes, n);
    for(int i = 0; i < primes->primes_number; i++){
        if(n % primes->primes[i] == 0){
            return false;
        }else if(n < primes->primes[i] * primes->primes[i]){
            return true;
        }
    }
    return true;
}

int main(void){

    struct Primes primes;
    primes_init(&primes);

    for(int i = 1; i < 123456789; i++){
        if (is_prime(&primes, i)) {
            printf("%d, ", i);
        }
    }
    printf("\n");

    primes_dest(&primes);
    return 0;
}
