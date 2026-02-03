#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    const int SIZE = 4096;
    const char *name = "OS-PROCESS";    // Shared memory name
    const char *message_0 = "Hello";
    const char *message_1 = "Pisey!";

    int shm_fd;
    void *ptr;

    // Create shared memory
    shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if(shm_fd == -1) {
        perror("shm_open failed");
        exit(1);
    }

    // Set size
    ftruncate(shm_fd, SIZE);

    // Map memory
    ptr = mmap(0, SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if(ptr == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }

    // Write to shared memory
    char *cptr = (char*) ptr;
    sprintf(cptr, "%s", message_0);
    cptr += strlen(message_0);
    sprintf(cptr, "%s", message_1);

    printf("Producer wrote: %s%s\n", message_0, message_1);

    munmap(ptr, SIZE);
    close(shm_fd);

    return 0;
}