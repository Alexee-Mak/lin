#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];    // reed  write
    pipe(pipefd);

    pid_t pid_who = fork();
    if (pid_who == 0) {    // doter
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);   // vvivod
        close(pipefd[1]);

        execlp("who", "who", nullptr);
        _exit(1);
    }

    pid_t pid_wc = fork();
    if (pid_wc == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        execlp("wc", "wc", nullptr);
        _exit(1);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(pid_who, nullptr, 0);
    waitpid(pid_wc, nullptr, 0);

    return 0;
}
