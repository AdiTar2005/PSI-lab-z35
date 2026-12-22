#include<stdbool.h>
#include<stdio.h>
#include <signal.h> 

volatile sig_atomic_t running = 1;

void stop(int sig) {(void)sig; running = 0; }

int main(int argc, char **argv){
    (void)argc;
    (void)argv;

    signal(SIGINT, stop);

    while (running)
    {
    }
    printf("End!\n");
    
    return 0;
}