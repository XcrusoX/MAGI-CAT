#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <unistd.h>

constexpr size_t BUFFER_SIZE = 4096;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "\x1b[1;31m[MAGI ERROR]\x1b[0m Insufficient parameters.\n";
        std::cerr << "Usage: " << argv[0] << " <target_file>\n";
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        std::cerr << "\x1b[1;31m[MAGI ERROR]\x1b[0m open failed: "
                  << std::strerror(errno) << "\n";
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read = 0;

    while (true) {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            if (errno == EINTR) {
                continue;
            }
            std::cerr << "\x1b[1;31m[MAGI ERROR]\x1b[0m read failed: "
                      << std::strerror(errno) << "\n";
            close(fd);
            return 1;
        }
        if (bytes_read == 0) {
            break;
        }

        ssize_t bytes_written = 0;
        while (bytes_written < bytes_read) {
            ssize_t result = write(
                STDOUT_FILENO,
                buffer + bytes_written,
                static_cast<size_t>(bytes_read - bytes_written)
            );
            if (result < 0) {
                if (errno == EINTR) {
                    continue;
                }
                std::cerr << "\n\x1b[1;31m[MAGI ERROR]\x1b[0m write failed: "
                          << std::strerror(errno) << "\n";
                close(fd);
                return 1;
            }
            bytes_written += result;
        }
    }

    close(fd);
    return 0;
}
