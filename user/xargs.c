/*************************************************************************
	> File Name: xargs.c
	> Author: 
	> Mail: 
	> Created Time: Wed 03 Dec 2025 10:57:16 PM CST
 ************************************************************************/
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXARG 32

int main(int argc, char *argv[]) {
    char buf[1024];
    int n;
    char *args[MAXARG];
    for (int i = 1; i < argc; i++) {
        args[i - 1] = argv[i];
    }
    int base = argc - 1;

    while ((n = read(0, buf, sizeof(buf))) > 0) {
        int p = 0;
        while (p < n) {
            while (p < n && (buf[p] == ' ' || buf[p] == '\n')) {
                p++;
            }
            if (p >= n) break;

            char token[128];
            int k = 0;
            while (p < n && buf[p] != ' ' && buf[p] != '\n') {
                token[k++] = buf[p++];
            }
            token[k] = '\0';

            args[base] = token;
            args[base + 1] = 0;

            if (fork() == 0) {
                exec(args[0], args);
                exit(0);
            }
            wait(0);
        }
    }
    exit(0);
}

