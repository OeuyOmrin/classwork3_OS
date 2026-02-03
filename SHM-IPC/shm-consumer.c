#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    const int SIZE = 4096;
    const char *name = "OS-PROCESS";   // Must match producer

    int shm_fd = shm_open(name, O_RDONLY, 0666);
    if(shm_fd == -1) {
        perror("shm_open failed");
        exit(1);
    }

    void *ptr = mmap(0, SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);
    if(ptr == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }

    printf("Consumer read: %s\n", (char*)ptr);

    munmap(ptr, SIZE);
    close(shm_fd);
    shm_unlink(name);   // Remove shared memory

    return 0;
}