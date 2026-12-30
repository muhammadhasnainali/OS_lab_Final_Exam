
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main()
{
    // Create child process
    pid_t pid = fork();

    if (pid < 0)
    {
        cout << "Fork failed!" << endl;
        return 1;
    }

    // Child process
    else if (pid == 0)
    {
        cout << "Child Process ID: " << getpid() << endl;

        exit(0);
    }

    // Parent process
    else
    {
        wait(NULL);

        cout << "Parent Process ID: " << getpid() << endl;

        cout << "Child completed" << endl;
    }

    return 0;
}
