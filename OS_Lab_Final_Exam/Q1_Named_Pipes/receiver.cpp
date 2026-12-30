
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>

using namespace std;

int main()
{
    const char *fifo = "/tmp/msg_fifo";

    if (mkfifo(fifo, 0666) == -1 && errno != EEXIST)
    {
        perror("mkfifo");
        return 1;
    }

    cout << "Receiver waiting for message..." << endl;

    int fd = open(fifo, O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    char buffer[100] = {0};

    read(fd, buffer, sizeof(buffer) - 1);

    cout << "Message received: " << buffer << endl;

    close(fd);

    unlink(fifo);

    return 0;
}

