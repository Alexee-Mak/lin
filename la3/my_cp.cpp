// Требуем соответствие стандартам POSIX.1-2008 и SUSv4 (X/Open 7)
#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <vector>
#include <string>

// Проверка версии стандарта на этапе компиляции
#if !defined(_POSIX_VERSION) || (_POSIX_VERSION < 200809L)
#error "Система не поддерживает требуемый стандарт POSIX.1-2008!"
#endif

#if !defined(_XOPEN_VERSION) || (_XOPEN_VERSION < 700)
#error "Система не поддерживает требуемый стандарт SUSv4 (X/Open 7)!"
#endif

struct Options {
    bool interactive = false; // -i
    bool verbose = false;     // -v
    bool preserve = false;    // -p
};

constexpr size_t BUFFER_SIZE = 65536; // 64 КБ

void print_error(const std::string& msg) {
    std::cerr << "my_cp: " << msg << ": " << std::strerror(errno) << "\n";
}

// Запрос подтверждения перезаписи (ключ -i)
bool confirm_overwrite(const std::string& dst_path) {
    std::cerr << "my_cp: перезаписать '" << dst_path << "'? (y/n): ";
    char response;
    if (read(STDIN_FILENO, &response, 1) > 0) {
        char discard;
        while (response != '\n' && read(STDIN_FILENO, &discard, 1) > 0 && discard != '\n');
        return (response == 'y' || response == 'Y');
    }
    return false;
}

// Копирование данных между дескрипторами через системные вызовы read/write
bool copy_fd(int src_fd, int dst_fd, const std::string& src_name, const std::string& dst_name) {
    std::vector<char> buffer(BUFFER_SIZE);
    ssize_t bytes_read;

    while ((bytes_read = read(src_fd, buffer.data(), buffer.size())) > 0) {
        ssize_t total_written = 0;
        while (total_written < bytes_read) {
            ssize_t bytes_written = write(dst_fd, buffer.data() + total_written, bytes_read - total_written);
            if (bytes_written == -1) {
                if (errno == EINTR) continue;
                print_error("ошибка записи в '" + dst_name + "'");
                return false;
            }
            total_written += bytes_written;
        }
    }

    if (bytes_read == -1) {
        print_error("ошибка чтения из '" + src_name + "'");
        return false;
    }

    return true;
}

// Копирование одного файла или стандартного потока
bool copy_file(const std::string& src_path, const std::string& dst_path, const Options& opts) {
    int src_fd = -1;
    int dst_fd = -1;
    struct stat src_stat{};
    bool is_stdin = (src_path == "-");
    bool is_stdout = (dst_path == "-");

    // 1. Открытие источника
    if (is_stdin) {
        src_fd = STDIN_FILENO;
        src_stat.st_mode = 0644;
    } else {
        if (stat(src_path.c_str(), &src_stat) == -1) {
            print_error("не удалось выполнить stat для '" + src_path + "'");
            return false;
        }
        if (S_ISDIR(src_stat.st_mode)) {
            std::cerr << "my_cp: '" << src_path << "' является каталогом (копирование каталогов не поддерживается)\n";
            return false;
        }
        src_fd = open(src_path.c_str(), O_RDONLY);
        if (src_fd == -1) {
            print_error("не удалось открыть '" + src_path + "' для чтения");
            return false;
        }
    }

    // 2. Открытие приемника
    if (is_stdout) {
        dst_fd = STDOUT_FILENO;
    } else {
        struct stat dst_stat{};
        if (stat(dst_path.c_str(), &dst_stat) == 0) {
            // Защита от копирования файла самого в себя
            if (!is_stdin && src_stat.st_dev == dst_stat.st_dev && src_stat.st_ino == dst_stat.st_ino) {
                std::cerr << "my_cp: '" << src_path << "' и '" << dst_path << "' — один и тот же файл\n";
                if (!is_stdin) close(src_fd);
                return false;
            }

            if (opts.interactive && !confirm_overwrite(dst_path)) {
                if (!is_stdin) close(src_fd);
                return true;
            }
        }

        mode_t mode = opts.preserve ? (src_stat.st_mode & 0777) : 0666;
        dst_fd = open(dst_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, mode);
        if (dst_fd == -1) {
            print_error("не удалось создать или открыть '" + dst_path + "'");
            if (!is_stdin) close(src_fd);
            return false;
        }
    }

    // 3. Копирование содержимого
    bool success = copy_fd(src_fd, dst_fd, src_path, dst_path);

    // 4. Сохранение прав и временных меток (ключ -p)
    if (success && opts.preserve && !is_stdin && !is_stdout) {
        if (fchmod(dst_fd, src_stat.st_mode & 0777) == -1) {
            print_error("не удалось сохранить права доступа для '" + dst_path + "'");
        }
        struct timespec times[2] = { src_stat.st_atim, src_stat.st_mtim };
        if (futimens(dst_fd, times) == -1) {
            print_error("не удалось сохранить время модификации для '" + dst_path + "'");
        }
    }

    // 5. Подробный вывод (ключ -v)
    if (success && opts.verbose) {
        std::cerr << "'" << src_path << "' -> '" << dst_path << "'\n";
    }

    if (!is_stdin) close(src_fd);
    if (!is_stdout) close(dst_fd);

    return success;
}

int main(int argc, char* argv[]) {
    Options opts;
    int opt;

    // Разбор ключей -i, -v, -p
    while ((opt = getopt(argc, argv, "ivp")) != -1) {
        switch (opt) {
            case 'i':
                opts.interactive = true;
                break;
            case 'v':
                opts.verbose = true;
                break;
            case 'p':
                opts.preserve = true;
                break;
            default:
                std::cerr << "Использование: " << argv << " [-ivp] ИСТОЧНИК... ПРИЕМНИК\n";
                return 1;
        }
    }

    int remaining_args = argc - optind;
    if (remaining_args < 2) {
        std::cerr << "my_cp: пропущен операнд, задающий файл\n";
        return 1;
    }

    std::vector<std::string> sources;
    for (int i = optind; i < argc - 1; ++i) {
        sources.emplace_back(argv[i]);
    }
    std::string destination = argv[argc - 1];

    struct stat dst_stat{};
    bool dst_is_dir = (destination != "-") && (stat(destination.c_str(), &dst_stat) == 0) && S_ISDIR(dst_stat.st_mode);

    if (sources.size() > 1 && !dst_is_dir) {
        std::cerr << "my_cp: указанная цель '" << destination << "' не является каталогом\n";
        return 1;
    }

    bool overall_success = true;

    for (const auto& src : sources) {
        if (src == "-") {
            if (dst_is_dir) {
                std::cerr << "my_cp: невозможно скопировать стандартный ввод в каталог\n";
                overall_success = false;
            } else {
                if (!copy_file("-", destination, opts)) overall_success = false;
            }
            continue;
        }

        std::string target_path = destination;
        if (dst_is_dir) {
            size_t slash_pos = src.find_last_of('/');
            std::string base_name = (slash_pos == std::string::npos) ? src : src.substr(slash_pos + 1);
            if (base_name.empty()) base_name = src;
            target_path = destination + "/" + base_name;
        }

        if (!copy_file(src, target_path, opts)) {
            overall_success = false;
        }
    }

    return overall_success ? 0 : 1;
}
