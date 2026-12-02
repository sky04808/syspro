#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void (*mysignal(int signo, void (*func)(int)))(int)
{
    struct sigaction act, oact;

    act.sa_handler = func;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oact) < 0)
        return SIG_ERR;
    return oact.sa_handler;
}

void alarmHandler(int signo)
{
    printf("Wake \033[32mup\033[0m\n");
    exit(0);
}

int main()
{
    mysignal(SIGALRM, alarmHandler);
    alarm(5);
    short i = 0;
    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
    }
}
