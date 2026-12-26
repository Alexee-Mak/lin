#include <iostream>
#include <cstdlib>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>

int main() {
    // queueeueu
    int msg_id = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msg_id == -1) {
        perror("msgget");
        return 1;
    }

    // memory
    int shm_id = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("shmget");
        return 1;
    }

    // simifiro
    int sem_id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("semget");
        return 1;
    }

    std::cout << "  objects IPC:\n"
              << "    Message Queue ID: " << msg_id << "\n"
              << "    Shared Memory ID: " << shm_id << "\n"
              << "    Semaphore ID:     " << sem_id << "\n\n";

    std::cout << " ***************\n";
    system("ipcs");


    if (msgctl(msg_id, IPC_RMID, nullptr) == -1) perror("msgctl IPC_RMID");
    if (shmctl(shm_id, IPC_RMID, nullptr) == -1) perror("shmctl IPC_RMID");
    if (semctl(sem_id, 0, IPC_RMID) == -1)       perror("semctl IPC_RMID");
    std::cout << " ***************\n";
    system("ipcs");

    return 0;
}
