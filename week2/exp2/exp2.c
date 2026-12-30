#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

void print_permissions(mode_t mode)
{
    printf("File permissions: ");
    printf("%c", (mode & S_IRUSR) ? 'r' : '-');
    printf("%c", (mode & S_IWUSR) ? 'w' : '-');
    printf("%c", (mode & S_IXUSR) ? 'x' : '-');
    printf("%c", (mode & S_IRGRP) ? 'r' : '-');
    printf("%c", (mode & S_IWGRP) ? 'w' : '-');
    printf("%c", (mode & S_IXGRP) ? 'x' : '-');
    printf("%c", (mode & S_IROTH) ? 'r' : '-');
    printf("%c", (mode & S_IWOTH) ? 'w' : '-');
    printf("%c\n", (mode & S_IXOTH) ? 'x' : '-');
}

void list_directory(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);

    if (dir == NULL)
    {
        perror("opendir failed");
        return;
    }

    printf("\nDirectory contents:\n");

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

int main()
{
    pid_t pid;
    int status;
    struct stat file_info;
    int fd;
    const char *message = "Hello, this is a test file!";

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0)
    {
        printf("Child Process ID: %d\n", getpid());
        fflush(stdout);
        printf("Child lists directory contents:\n");
        fflush(stdout);

        execlp("ls", "ls", "-l", (char *)NULL);

        perror("exec failed");
        exit(1);
    }
    else
    {
        printf("Parent Process ID: %d\n", getpid());
        fflush(stdout);

        wait(&status);

        if (WIFEXITED(status))
        {
            printf("Child exited with status: %d\n",
                   WEXITSTATUS(status));
        }

        printf("\nChecking example.txt using stat:\n");

        if (stat("example.txt", &file_info) == 0)
        {
            printf("File exists\n");
            print_permissions(file_info.st_mode);
            printf("File size: %ld bytes\n",
                   (long)file_info.st_size);
        }
        else
        {
            perror("stat failed");
        }

        list_directory(".");

        printf("\nCreating testfile.txt:\n");

        fd = open("testfile.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd < 0)
        {
            perror("open failed");
            exit(1);
        }

        if (write(fd, message, 27) < 0)
        {
            perror("write failed");
            close(fd);
            exit(1);
        }

        printf("Data written successfully\n");

        close(fd);

        printf("File closed successfully\n");
        printf("\nProgram completed successfully.\n");

        exit(0);
    }

    return 0;
}