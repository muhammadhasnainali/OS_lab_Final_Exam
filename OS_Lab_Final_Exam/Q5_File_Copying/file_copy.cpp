
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main()
{
    char buffer[32];

    // Open source file for reading
    int source = open("source.txt", O_RDONLY);

    if (source == -1)
    {
        perror("Source file error");
        return 1;
    }

    // Create or overwrite backup file
    int backup = open("backup.txt",
                      O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (backup == -1)
    {
        perror("Backup file error");
        close(source);
        return 1;
    }

    // Read and copy file contents
    ssize_t bytes;

    while ((bytes = read(source, buffer, sizeof(buffer))) > 0)
    {
        write(backup, buffer, bytes);
    }

    // Close file descriptors
    close(source);
    close(backup);

    cout << "File copied successfully!" << endl;

    // Display backup file contents
    int fd = open("backup.txt", O_RDONLY);

    if (fd != -1)
    {
        char display[100];
        ssize_t count = read(fd, display, sizeof(display));

        if (count > 0)
        {
            cout << "Backup file contents: ";
            cout.write(display, count);
            cout << endl;
        }

        close(fd);
    }

    return 0;
}
