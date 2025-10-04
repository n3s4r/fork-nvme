#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2, pid3;

    printf("Original Process: PID = %d\n", getpid());

    pid1 = fork(); // First fork

    if (pid1 < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid1 == 0) {
        // First child process
        printf("Child 1: PID = %d, Parent PID = %d\n", getpid(), getppid());

        pid2 = fork(); // Second fork inside first child

        if (pid2 < 0) {
            perror("Fork failed");
            return 1;
        } else if (pid2 == 0) {
            // Second child (grandchild of the original process)
            printf("Child 2: PID = %d, Parent PID = %d\n", getpid(), getppid());

            pid3 = fork(); // Third fork inside second child

            if (pid3 < 0) {
                perror("Fork failed");
                return 1;
            } else if (pid3 == 0) {
                // Third child (great-grandchild of the original process)
                printf("Child 3: PID = %d, Parent PID = %d\n", getpid(), getppid());
            } else {
                wait(NULL); // Child 2 waits for Child 3
                printf("Child 2 (PID = %d) finished waiting for Child 3 (PID = %d)\n", getpid(), pid3);
            }
        } else {
            wait(NULL); // Child 1 waits for Child 2
            printf("Child 1 (PID = %d) finished waiting for Child 2 (PID = %d)\n", getpid(), pid2);
        }
    } else {
        // Original process forks again to create a parallel branch
        pid2 = fork();

        if (pid2 < 0) {
            perror("Fork failed");
            return 1;
        } else if (pid2 == 0) {
            // Another child process from the original process
            printf("Child 4: PID = %d, Parent PID = %d\n", getpid(), getppid());
        } else {
            // Original process forks one last time
            pid3 = fork();

            if (pid3 < 0) {
                perror("Fork failed");
                return 1;
            } else if (pid3 == 0) {
                // Another child process from the original process
                printf("Child 5: PID = %d, Parent PID = %d\n", getpid(), getppid());
            } else {
                // Original process waits for both branches
                wait(NULL);
                wait(NULL);
                wait(NULL);
                printf("Original Process (PID = %d) finished waiting for all children.\n", getpid());
            }
        }
    }

    return 0;
}
