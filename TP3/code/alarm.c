#include "csapp.h"
#include <stdio.h>

char* message = "bip\n";
char* bye_message = "bye\n";

int count = 0;

void alarm_handler(int sig){
    count++;
    if(count == 6){
        Fputs(bye_message, stdout);
        exit(0);
    }

    else{
        Fputs(message, stdout);
        alarm(1);
    }
}

int main(int argc, char const *argv[])
{
    Signal(SIGALRM, alarm_handler);
    alarm(1);
    while (1)
    {
    
    }
    
    return 0;
}
