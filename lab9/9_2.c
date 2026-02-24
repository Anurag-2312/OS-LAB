#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2]; // fd[0] -> read end, fd[1] -> write end
    int x;

    char y1[2][20] = {"OS", "Lab"};  
    char y2[20];                     

    // Create pipe
    x = pipe(fd);
    if (x == -1) {
        printf("Error to create pipe\n");
        return 1;
    }

    int pid = fork(); // Create child process

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {  
        close(fd[1]); 

        // Read two messages from pipe
        read(fd[0], y2, sizeof(y2));
        printf("Child reading from pipe: %s\n", y2);

        read(fd[0], y2, sizeof(y2));
        printf("Child reading from pipe: %s\n", y2);

        close(fd[0]); // Close reading end after reading
    } 
    else {  
        close(fd[0]); // Close reading end in parent

        // Parent writes two messages
        printf("Parent writing to pipe: %s\n", y1[0]);
        write(fd[1], y1[0], sizeof(y1[0]));

        printf("Parent writing to pipe: %s\n", y1[1]);
        write(fd[1], y1[1], sizeof(y1[1]));

        close(fd[1]); // Close writing end after writing
    }

    return 0;
}

