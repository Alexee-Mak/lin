#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

std::string get_name(pid_t pid) {
    std::string path = "/proc/" + std::to_string(pid) + "/comm";
    std::ifstream file(path);
    std::string name;
    if (file.is_open()) 
        std::getline(file, name);
    else 
        name = "(процесс завершился или нет доступа)";
    
    return name;
}

int main() {

    pid_t pid = getpid();
    pid_t ppid = getppid();

    std::string a = get_name(ppid);

    std::cout << "PID   =>   " << pid  << std::endl;
    std::cout << "PPID  =>   " << ppid << " (" << a << ")"<< std::endl;

    //////////////////////////////

pid_t fork_res = fork();

    if (fork_res < 0) {
        std::cerr << "Ошибка вызова fork()\n";
        return 1;
    }

    pid = getpid();
    ppid = getppid();
    а = get_name(ppid);

    if (fork_res == 0) 
        std::cout << "[ПОТОМОК]  PID: " << pid 
                  << " | PPID: " << ppid << " (" << a<< ")\n";
     else{ 
        std::cout << "[РОДИТЕЛЬ] PID: " << pid 
                  << " | PPID: " << ppid << " (" << a<< ")\n";
        wait(nullptr);
    }



    return 0;
}
