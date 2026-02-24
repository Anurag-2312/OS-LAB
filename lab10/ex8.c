#include <stdio.h>
#include <pthread.h>
#include <ctype.h>  
#include <string.h> 

void *example(void *arg) {
    char *name = (char *)arg; 
    
    for (int i = 0; name[i] != '\0'; i++) {
        name[i] = toupper(name[i]);
    }

    return NULL;
}

int main() {
    pthread_t x1;
    char name[] = "Anurag";  

    pthread_create(&x1, NULL, example, (void *)name);
    pthread_join(x1, NULL);

    printf("Name in uppercase: %s\n", name);

    return 0;
}

