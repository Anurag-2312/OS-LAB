#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2]; // fd[0] -> read end, fd[1] -> write end
    int x;

    char y1[2][20] = {"OS", "Lab"};  
    char y2[20];                     

   
    x = pipe(fd);
    if (x == -1) {
        printf("Error to create pipe\n");
        return 1;
    }

    printf("Writing to pipe is: %s\n", y1[0]);
    write(fd[1], y1[0], sizeof(y1[0]));
    read(fd[0], y2, sizeof(y2));
    printf("Reading from pipe is: %s\n", y2);

    printf("Writing to pipe is: %s\n", y1[1]);
    write(fd[1], y1[1], sizeof(y1[1]));
    read(fd[0], y2, sizeof(y2));
    printf("Reading from pipe is: %s\n", y2);

    close(fd[0]);
    close(fd[1]);

    return 0;
}

