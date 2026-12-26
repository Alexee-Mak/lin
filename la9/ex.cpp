#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <atomic>
#include <ctime>

std::atomic<bool> keep_running(true);

struct ThreadData {
    int thread_num;
    int sleep_sec;
};

void* worker_thread(void* arg) {
    ThreadData* data = static_cast<ThreadData*>(arg);
    pid_t tid = syscall(SYS_gettid);
    
    std::cout << "[Potok #" << data->thread_num << "] started. "
              << "TID (LWP): " << tid 
              << ", pthread_self: " << pthread_self() << "\n";

    struct timespec ts = {0, 100000000};
    int step = 0;

    while (keep_running.load()) {
        ++step;
        for (int i = 0; i < data->sleep_sec * 10; ++i) {
            if (!keep_running.load()) break;
            nanosleep(&ts, nullptr);
        }
        
        if (keep_running.load()) {
            std::cout << "[Potok #" << data->thread_num << " | TID " << tid 
                      << "] made iteration #" << step << "\n";
        }
    }

    std::cout << "[Potok #" << data->thread_num << " | TID " << tid 
              << "] Get signal to stop. Stoping...\n";
    
    pthread_exit(nullptr);
}

int main() {
    const int NUM_THREADS = 3;
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    std::cout << " Main process start. PID: " << getpid() << "\n";
    //std::cout << " HINT:  ps -T -p " << getpid() << "\n";

    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].thread_num = i + 1;
        thread_data[i].sleep_sec = i + 1;

        int rc = pthread_create(&threads[i], nullptr, worker_thread, &thread_data[i]);
        if (rc != 0) {
            std::cerr << "eroro potok #" << (i + 1) << "\n";
            return 1;
        }
    }

    std::cout << "\n>>> make [Enter] to stop ... <<<\n\n";
    std::cin.get();

    std::cout << "\n[Main] ystanovka flaga end (keep_running = false)...\n";
    keep_running.store(false);

    for (int i = 0; i < NUM_THREADS; ++i) {
        int rc = pthread_join(threads[i], nullptr);
        if (rc != 0) {
            std::cerr << "eroor wait potok #" << (i + 1) << "\n";
        } else {
            std::cout << " [Main] Potok #" << (i + 1) << "  goog join) \n";
        }
    }

    std::cout << " [Main] all potoks end. END\n";
    return 0;
}
