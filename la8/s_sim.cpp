#include <iostream>
#include <cstdlib>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <semaphore.h>

const char* SHM_NAME  = "/my_posix_shm";
const char* SEM1_NAME = "/sem_turn_1";
const char* SEM2_NAME = "/sem_turn_2";

int main(int argc, char* argv[]) {
    if (argc != 3) 
        return 1;

    int steps = std::atoi(argv[2]);
    if (steps <= 0) 
        return 1;

    int shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (shm_fd == -1) {
        perror(" no proc1 ");
        return 1;
    }

    long long* shared_num = static_cast<long long*>(
        mmap(nullptr, sizeof(long long), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0)
    );
if (shared_num == MAP_FAILED) { 
perror("mmap"); 
return 1; }

    sem_t* sem1 = sem_open(SEM1_NAME, 0);
    sem_t* sem2 = sem_open(SEM2_NAME, 0);
    if (sem1 == SEM_FAILED || sem2 == SEM_FAILED) { perror("sem_open"); return 1; }


    for (int i = 0; i < steps; ++i) {
        sem_wait(sem2); 

        long long expected = *shared_num + 1;
        (*shared_num)++;
        long long actual = *shared_num;

        std::cout << "[Proc 2] waiting: " << expected << "; get:" << actual << "\n";

        sem_post(sem1); 
    }


    munmap(shared_num, sizeof(long long));
    close(shm_fd);
    sem_close(sem1);
    sem_close(sem2);

    return 0;
}
