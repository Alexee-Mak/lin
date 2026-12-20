#include <iostream>
#include <fstream>
#include <csignal>
#include <cstring>
#include <cerrno>
#include <unistd.h>
#include <fcntl.h>
// kill -TERM <pid>
static std::ofstream logfile("signals.log", std::ios::app);

void on_sigint(int) {
    const char msg[] = "SIGINT caught\n";
    int fd = open("signals.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0) {
        write(fd, msg, sizeof(msg) - 1);
        close(fd);
    }
}

int main() {

    struct sigaction sa_int{};
    sa_int.sa_handler = on_sigint;    // signal -- vizof
    sigemptyset(&sa_int.sa_mask);
    //sa_int.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa_int, nullptr);

    struct sigaction sa_pipe{};
    sa_pipe.sa_handler = SIG_IGN;
    sigemptyset(&sa_pipe.sa_mask);
    sa_pipe.sa_flags = 0;
    sigaction(SIGPIPE, &sa_pipe, nullptr);

    std::cout << "PID = " << getpid() << "\n";
    std::cout << "Press Ctrl+C to trigger SIGINT (logged).\n";
    std::cout << "SIGPIPE will be triggered by writing to a closed pipe.\n";


    int fds[2];
    if (pipe(fds) == 0) {
        close(fds[0]);                 
        ssize_t n = write(fds[1], "x", 1);
        if (n == -1 && errno == EPIPE) {
            std::cout << "SIGPIPE ignored, write returned EPIPE (as expected)\n";
        } else {
            std::cout << "Unexpected write result: " << n << "\n";
        }
        close(fds[1]);
    }

    std::cout << "Waiting for SIGINT...\n";
    while (true) {
        pause();   
    }

    return 0;
}