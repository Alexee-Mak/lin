#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <atomic>

const int N = 4;  // fly
const int H = 10; // gorshok

int honey = 0; // count
std::atomic<bool> running(true);

sem_t sem_mutex;       // Защита горшка (1)
sem_t sem_empty_slots; // free 
sem_t sem_bear_wakeup; // for bear

void* bear_thread(void*) {
    while (running.load()) {
        sem_wait(&sem_bear_wakeup);
        if (!running.load()) break;

        sem_wait(&sem_mutex);
        std::cout << " [Bear] WAKE UP! and eat hony (" << honey << " count )...\n";
        sleep(1);
        honey = 0;
        std::cout << " [Bear] Go  to bad.\n\n";
        sem_post(&sem_mutex);


        for (int i = 0; i < H; ++i) 
            sem_post(&sem_empty_slots);
        
    }

    std::cout << " [Медведь] ENDD.\n";
    return nullptr;
}

void* bee_thread(void* arg) {
    int id = *(int*)arg;
    struct timespec ts = {0, (200 + id * 100) * 1000000L};

    while (running.load()) {
        nanosleep(&ts, nullptr);
        if (!running.load()) break;

        sem_wait(&sem_empty_slots);
        if (!running.load()) break;

        sem_wait(&sem_mutex);
        ++honey;
        std::cout << " [Fly #" << id << "] make hony. Count: " << honey << "/" << H << "\n";

        if (honey == H) {
            std::cout << " [Fly #" << id << "] Gorsshok full! bear...\n";
            sem_post(&sem_bear_wakeup);
        }
        sem_post(&sem_mutex);
    }

    std::cout << " [Fly #" << id << "] END.\n";
    return nullptr;
}

int main() {
    sem_init(&sem_mutex, 0, 1);
    sem_init(&sem_empty_slots, 0, H);
    sem_init(&sem_bear_wakeup, 0, 0);

    pthread_t bear;
    pthread_t bees[N];
    int bee_ids[N];

    std::cout << " STARING [Enter] ...\n\n";

    pthread_create(&bear, nullptr, bear_thread, nullptr);
    for (int i = 0; i < N; ++i) {
        bee_ids[i] = i + 1;
        pthread_create(&bees[i], nullptr, bee_thread, &bee_ids[i]);
    }

    std::cin.get();

    running.store(false);
    sem_post(&sem_bear_wakeup);
    for (int i = 0; i < N; ++i) {
        sem_post(&sem_empty_slots);
    }

    pthread_join(bear, nullptr);
    for (int i = 0; i < N; ++i) {
        pthread_join(bees[i], nullptr);
    }

    sem_destroy(&sem_mutex);
    sem_destroy(&sem_empty_slots);
    sem_destroy(&sem_bear_wakeup);

    std::cout << "\n ENDING\n";
    return 0;
}