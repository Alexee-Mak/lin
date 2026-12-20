#include <iostream>
#include <cstdlib>

int main() {
    if (system("iconv -f UTF-8 -t WINDOWS-1251 task2_2.c -o qwe") != 0) {
        std::cerr << "iconv failed\n";
        return 1;
    }

    if (system("GZIP=-9 tar -czf qwe.tar.gz qwe") != 0) {
        std::cerr << "tar failed\n";
        return 1;
    }

    std::cout << "220 OK\n";
    return 0;
}