#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstdlib>

int main() {
   
    const char* program_path = "/usr/bin/mc";


    char* args[] = {
        const_cast<char*>("mc"),
        const_cast<char*>("/tmp"), 
        nullptr
    };

    pid_t pid = fork();

    if (pid < 0) {
        perror("Ошибка вызова fork()");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        std::cout << "[Потомок] Запуск " << program_path << " через execv" << std::endl;
        
        execv(program_path, args);

        
        perror("Ошибка вызова execv()");
        _exit(EXIT_FAILURE); 

    } else {
        
        wait(nullptr);
        std::cout << "[Родитель] Дочерняя программа завершилась " << std::endl;
        
    }

    return EXIT_SUCCESS;
}
