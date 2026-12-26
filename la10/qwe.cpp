#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <ctime>

const int N = 4;
const int H = 10;

int honey = 0;

sem_t sem_mutex;
sem_t sem_empty_slots;
sem_t sem_bear_wakeup;

void* bear_thread(void*) {
    while (true) {
        sem_wait(&sem_bear_wakeup);

        sem_wait(&sem_mutex);
        std::cout << " [Bear] WAKE UP! eat hony (" << honey << " count)...\n";
        sleep(1);
        honey = 0;
        std::cout << " [Bear] end eat. go to bad.\n\n";
        sem_post(&sem_mutex);

        for (int i = 0; i < H; ++i) {
            sem_post(&sem_empty_slots);
        }
    }
    return nullptr;
}

void* bee_thread(void* arg) {
    int id = *(int*)arg;
    struct timespec ts = {0, (200 + id * 100) * 1000000L};

    while (true) {
        nanosleep(&ts, nullptr);

        sem_wait(&sem_empty_slots);

        sem_wait(&sem_mutex);
        ++honey;
        std::cout << " [Fly #" << id << "] make hony. Now: " << honey << "/" << H << "\n";

        if (honey == H) {
            std::cout << " [Fly #" << id << "] gorshok FULL!\n";
            sem_post(&sem_bear_wakeup);
        }
        sem_post(&sem_mutex);
    }
    return nullptr;
}

int main() {
    sem_init(&sem_mutex, 0, 1);
    sem_init(&sem_empty_slots, 0, H);
    sem_init(&sem_bear_wakeup, 0, 0);

    pthread_t bear;
    pthread_t bees[N];
    int bee_ids[N];

    pthread_create(&bear, nullptr, bear_thread, nullptr);
    for (int i = 0; i < N; ++i) {
        bee_ids[i] = i + 1;
        pthread_create(&bees[i], nullptr, bee_thread, &bee_ids[i]);
    }

    std::cin.get();
    return 0;
}
