#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    for (int i = 0; i < atoi(argv[1]); i++)
    {
        switch (fork())
        {
        case -1:
            perror("fork");
            exit(1);
        case 0:
            srand(time(NULL));
            for (int j = 0; j < atoi(argv[2]); j++)
            {
                int delai = rand() % 101;
                struct timespec ts = {0, delai * 1000000L};
                nanosleep(&ts, NULL);
                printf("Activité rang %d : identifiant = %d (delai = %d)\n", i, getpid(), delai);
            }
            exit(i);
        }
    }
    for (int i = 0; i < atoi(argv[1]); i++)
    {
        int status;
        int n = wait(&status);
        status = WEXITSTATUS(status);
        if (n == -1)
        {
            perror("terminaison fils");
            exit(1);
        }
        printf("Valeur retourné par le fils %d\n", status);
    }
}