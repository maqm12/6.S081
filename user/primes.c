/*************************************************************************
	> File Name: primes.c
	> Author: 
	> Mail: 
	> Created Time: Wed 03 Dec 2025 08:17:59 PM CST
 ************************************************************************/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void sieve(int p_left[2]) {
    close(p_left[1]);
    int p;
    if (read(p_left[0], &p, sizeof(p)) == 0) {
        close(p_left[0]);
        exit(0);
    }
    printf("prime %d\n", p);

    int p_right[2];
    pipe(p_right);
    if (fork() == 0) {
        sieve(p_right);
        exit(0);
    }
    close(p_right[0]);
    int num;
    while (read(p_left[0], &num, sizeof(num)) != 0) {
        if (num % p != 0) {
            write(p_right[1], &num, sizeof(num));
        }
    }
    close(p_left[0]);
    close(p_right[1]);
    wait(0);
    exit(0);
}

int main(int argc, char **argv) {
    int p[2];
    pipe(p);
    if (fork() == 0) {
        sieve(p);
        exit(0);
    }
    close(p[0]);
    for (int i = 2; i <= 35; i++) {
        write(p[1], &i, sizeof(i));
    }
    close(p[1]);
    wait(0);
    exit(0);
}

