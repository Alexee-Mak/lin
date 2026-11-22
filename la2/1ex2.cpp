#include <iostream>
#include <cstring>
#include <cerrno>
#include <sys/stat.h>
#include <unistd.h>

void show_uid(const char* label, const char* path) {
    struct stat st{};
    if (stat(path, &st) == -1) {
        std::cerr << "Ошибка stat: " << std::strerror(errno) << '\n';
        return;
    }
    std::cout << label << st.st_uid << '\n';
}

int main() {
    const char* path = "myfile.txt";
    const uid_t new_uid = 1000;

    show_uid("UID до:    ", path);

    if (chown(path, new_uid, static_cast<gid_t>(-1)) == -1) {
        std::cerr << "Ошибка chown: " << std::strerror(errno) << '\n';
        return 1;
    }

    show_uid("UID после: ", path);

    return 0;
}
