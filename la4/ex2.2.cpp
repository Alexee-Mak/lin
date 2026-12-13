#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstdlib>

int main() {

    const char* filename = "file.txt";
    const char* editor = "nano";

    pid_t pid = fork();

    if (pid < 0) {
        perror("Ошибка вызова fork()");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        std::cout << "[Потомок] Открыт файл " << filename << " в " << editor << std::endl;

        
        execlp(editor, editor, filename, static_cast<char*>(nullptr));

        perror("Ошибка вызова execlp()");
        _exit(EXIT_FAILURE);

    } else {
        wait(nullptr);
            std::cout << "[Родитель] Редактор закрыт. ";
        
    }

    return EXIT_SUCCESS;
}
