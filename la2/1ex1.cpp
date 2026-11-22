#include <iostream>
#include <ctime>
#include <cstring>
#include <cerrno>
#include <sys/stat.h>
#include <sys/statvfs.h>

void print_stat(const char* title, const struct stat& st) {
    std::cout << "=== " << title << " ===\n"
              << "  Inode:      " << st.st_ino << '\n'
              << "  Устройство: " << st.st_dev << '\n'
              << "  Ссылки:     " << st.st_nlink << '\n'
              << "  Режим:      0" << std::oct << st.st_mode << std::dec << '\n'
              << "  UID / GID:  " << st.st_uid << " / " << st.st_gid << '\n'
              << "  Размер:     " << st.st_size << " Б\n"
              << "  Блоки:      " << st.st_blocks << '\n'
              << "  Изменён:    " << std::ctime(&st.st_mtime);
}

int main() {
    const char* path = "/etc/passwd";
    struct stat st{}, lst{};
    struct statvfs vfs{};

    if (lstat(path, &lst) == -1 || statvfs(path, &vfs) == -1) {
        std::cerr << "Ошибка: " << std::strerror(errno) << '\n';
        return 1;
    }

    print_stat("Файл (lstat)", lst);

    if (S_ISLNK(lst.st_mode) && stat(path, &st) == 0) {
        print_stat("Цель ссылки (stat)", st);
    }

    unsigned long long fr = vfs.f_frsize;
    std::cout << "\n=== Файловая система (statvfs) ===\n"
              << "  ID ФС:         0x" << std::hex << vfs.f_fsid << std::dec << '\n'
              << "  Флаги:         0x" << std::hex << vfs.f_flag << std::dec << '\n'
              << "  Макс. имя:     " << vfs.f_namemax << '\n'
              << "  Блок/Фрагмент: " << vfs.f_bsize << " / " << fr << " Б\n"
              << "  Объём:         " << ((vfs.f_blocks * fr) >> 20) << " МБ\n"
              << "  Свободно:      " << ((vfs.f_bfree * fr) >> 20) << " МБ\n"
              << "  Доступно:      " << ((vfs.f_bavail * fr) >> 20) << " МБ\n"
              << "  Inodes:        " << vfs.f_ffree << " / " << vfs.f_files << '\n';

    return 0;
}
