/*************************************************************************
	> File Name: sleep.c
	> Author:maqm 
	> Mail: 3244146481@qq.com
	> Created Time: Mon 01 Dec 2025 05:36:59 PM CST
 ************************************************************************/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main (int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(2, "Usage: sleep...\n");
        exit(1);
    }
    int n = atoi(argv[1]);
    sleep(n);
    exit(0);
}
