#include <iostream>
#include <string>
#include <csignal>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>

void fun(pid_t pid){
if (kill(pid, SIGTERM) == -1) {
        std::cerr << "kill(SIGTERM) failed: " << std::strerror(errno) << "\n";
        if (errno == ESRCH) return ;
return;
    }

    sleep(1);

    if (kill(pid, 0) == 0 || errno == EPERM) {
        if (kill(pid, SIGKILL) == -1) {
            std::cerr << "kill(SIGKILL) failed: " << std::strerror(errno) << "\n";
            return ;
        }
        std::cout << "Process " << pid << " forcefully killed with SIGKILL\n";
    } else {
        std::cout << "Process " << pid << " terminated gracefully with SIGTERM\n";
    }
}
int main() {
 
std::cout << "  PID (-1)  =>  " ;

pid_t pidd  = -1;
//pid_t pidd = getpid();

std::cin >> pidd ;

if(pidd  <= 0){
fun(getpid());
} else {
fun(pidd);
}
 


    std::cout << "Сигнал отправлен процессу " << pidd << "\n";
    return 0;
}
