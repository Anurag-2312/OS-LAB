#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void createProcessTree(int depth) {
    if (depth == 0) {
        return;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child process created: PID = %d, Parent PID = %d\n", getpid(), getppid());
        createProcessTree(depth - 1);
        exit(0);
    } else {
        printf("Parent process: PID = %d, Child PID = %d\n", getpid(), pid);
    }
}

int main() {
    int depth = 3; 
        printf("Root process: PID = %d\n", getpid());
        createProcessTree(depth);

    return 0;
}
