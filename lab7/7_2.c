#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void create_child_process() {
    if (fork() == 0) {
        printf("Hello from child\n");
        exit(0);
    } else {
        sleep(1); 
        printf("Child has terminated\n");
    }
}

int main() {
    printf("Hello from parent\n");
    create_child_process();
    printf("Bye\n");
    return 0;
}
