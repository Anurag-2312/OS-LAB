#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<unistd.h>

int main(int argc , char *argv[])
{
printf("PID of a.c programn= %d\n" , getpid());
execv("./prog2",argv);
printf("end of a.c program");
return 0;
}
