#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>

void* worker(void* arg) {
    int id = *(int*)arg;
    while (true) {
        std::cout << "Potok #" << id << " | TID: " << syscall(SYS_gettid) << "\n";
        sleep(1);
    }
    return nullptr;
}

int main() {
    std::cout << "PID: " << getpid() << "\n"; // ps -T -p
    
    pthread_t t[3];
    int ids[3] = {1, 2, 3};

    for (int i = 0; i < 3; ++i) {
        pthread_create(&t[i], nullptr, worker, &ids[i]);
    }

    std::cin.get();
    return 0;
}
