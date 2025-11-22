#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

#define SHM_NAME "/my_shared_mem"
#define SEM_NAME "/my_sem"

int main() {
    srand(time(NULL));

    // Create or open shared memory
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(int));
    int* number = (int*) mmap(0, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);

    // Open or create semaphore
    sem_t* sem = sem_open(SEM_NAME, O_CREAT, 0666, 1);

    for (int i = 0; i < 10; i++) {
        sem_wait(sem);   // lock

        int n = *number;
        std::cout << "Process PID " << getpid() << " read: " << n << std::endl;

        // toss coin until result = 2
        while (rand() % 2 == 1 && n < 1000) {
            n++;
            std::cout << "Process " << getpid() << " wrote: " << n << std::endl;
            *number = n;
        }

        sem_post(sem);   // unlock
        usleep(100000);  // small delay
    }

    munmap(number, sizeof(int));
    close(shm_fd);
    return 0;
}
