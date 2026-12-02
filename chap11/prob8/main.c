#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <setjmp.h>
#include <signal.h>

void p1();
void intHandler(int signo);
jmp_buf env;

int main()
{
    signal(SIGINT, intHandler);
    if (setjmp(env) != 0) {
        printf("\033[35mReturn\033[0m due to interrupt\n");
        exit(0);
    }
    else printf("First pass\n");
    p1();
}

void p1()
{
    while (1) {
        printf("Loop\n");
        sleep(1);
    }
}

void intHandler(int signo)
{
    printf("Interrupt\n");
    longjmp(env, 1);
}
