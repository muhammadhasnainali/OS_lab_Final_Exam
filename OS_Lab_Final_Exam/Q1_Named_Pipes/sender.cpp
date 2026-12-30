
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main()
{
    const char *fifo = "/tmp/msg_fifo";

    int fd = open(fifo, O_WRONLY);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    const char *message = "Hello OS";

    write(fd, message, strlen(message) + 1);

    cout << "Message sent: " << message << endl;

    close(fd);

    return 0;
}
