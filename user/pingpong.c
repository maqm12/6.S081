/*************************************************************************
	> File Name: pingpong.c
	> Author: 
	> Mail: 
	> Created Time: Mon 01 Dec 2025 07:23:49 PM CST
 ************************************************************************/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main () {
    int pp2c[2];
    int pc2p[2];
    pipe(pp2c);
    pipe(pc2p);
    if(fork() == 0) {
        close(pp2c[1]);
        close(pc2p[0]);
        char buf;
        read(pp2c[0], &buf, sizeof(buf));
        //printf("child recived: %c\n", buf);
        write(pc2p[1], &buf, sizeof(buf));
        close(pp2c[0]);
        close(pc2p[1]);
        printf("%d: received ping\n", getpid());
        exit(0);
    } else {
        close(pp2c[0]);
        close(pc2p[1]);
        char buf = 'a';
        write(pp2c[1], &buf, sizeof(buf));
        //printf("parent sent: %c\n", buf);
        read(pc2p[0], &buf, sizeof(buf));
        close(pc2p[0]);
        close(pp2c[1]);
        printf("%d: received pong\n", getpid());
    }
    exit(0);

}
