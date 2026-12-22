#include <iostream>
#include <vector>
#include <numeric>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

const char* FIFO_REQ = "/tmp/fifo_req";
const char* FIFO_RES = "/tmp/fifo_res";

int main() {
    mkfifo(FIFO_REQ, 0666);
    mkfifo(FIFO_RES, 0666);

    std::cout << "Waiting...\n";

    int fd_req = open(FIFO_REQ, O_RDONLY);
    int fd_res = open(FIFO_RES, O_WRONLY);

 
    size_t count = 0;
    if (read(fd_req, &count, sizeof(count)) > 0 && count > 0) {
        std::vector<int> numbers(count);
        read(fd_req, numbers.data(), count * sizeof(int));

        double sum = std::accumulate(numbers.begin(), numbers.end(), 0.0);
        double avg = sum / count;

        std::cout << "Count number => " << count << ". Avarage => " << avg << '\n';

        write(fd_res, &avg, sizeof(avg));
    } else 
        std::cout << "no numbers.\n";
    
close(fd_req);
    close(fd_res);
    unlink(FIFO_REQ);
    unlink(FIFO_RES);

    return 0;
}
