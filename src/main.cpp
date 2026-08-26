#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <cerrno>
#include <cstring>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    // 1. Argument Check
    if (argc < 2) {
        std::cerr << "\x1b[1;31m[MAGI SYSTEM ERROR]\x1b[0m Insufficient parameters.\n";
        std::cerr << "Execution: " << argv[0] << " <target_file>\n";
        return 1;
    }

    // 2. The Syscall: Request a File Descriptor (FD) from the Linux Kernel
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        std::cerr << "\x1b[1;31m[MAGI SYSTEM ERROR]\x1b[0m FD Allocation Failed: "
                  << strerror(errno) << "\n";
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // 3. The Syscall: Read raw bytes from disk into memory
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        ssize_t bytes_written = 0;

        // 4. The Syscall: Push raw bytes from memory directly to the terminal
        while (bytes_written < bytes_read) {
            ssize_t result = write(STDOUT_FILENO, buffer + bytes_written, bytes_read - bytes_written);
            if (result < 0) {
                std::cerr << "\n\x1b[1;31m[MAGI SYSTEM ERROR]\x1b[0m STDOUT Stream Terminated.\n";
                close(fd);
                return 1;
            }
            bytes_written += result;
        }
    }

    if (bytes_read < 0) {
        std::cerr << "\x1b[1;31m[MAGI SYSTEM ERROR]\x1b[0m Hardware Read Fault.\n";
    }

    // 5. The Syscall: Release the File Descriptor back to the Kernel
    close(fd);
    return 0;
}
