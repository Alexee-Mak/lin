#include <iostream>
#include <vector>
#include <fcntl.h>
#include <unistd.h>

const char* FIFO_REQ = "/tmp/fifo_req";
const char* FIFO_RES = "/tmp/fifo_res";

int main() {
    std::cout << " Vvod count numberes =>  ";
    size_t count ;
    if (!(std::cin >> count) || count <= 0) {
        std::cerr << "Peredelat chymba.\n";
        return 1;
    }

    std::vector<int> numbers(count);
    std::cout << " Vvod " << count << " numberes:\n";
    for (size_t i = 0; i < count; ++i) 
        std::cin >> numbers[i];
    

    int fd_req = open(FIFO_REQ, O_WRONLY);
    if (fd_req == -1) {
        std::cerr << "no server \n";
        return 1;
    }
    int fd_res = open(FIFO_RES, O_RDONLY);

    write(fd_req, &count, sizeof(count));
    write(fd_req, numbers.data(), count * sizeof(int));


    double avg = 0.0;
    if (read(fd_res, &avg, sizeof(avg)) > 0) 
        std::cout << "Otvet => " << avg << '\n';
    

    close(fd_req);
    close(fd_res);

    return 0;
}
