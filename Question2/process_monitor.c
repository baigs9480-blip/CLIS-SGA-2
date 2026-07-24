#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

#define CHILD_COUNT 3

int main(void) {
    pid_t children[CHILD_COUNT];
    int finished[CHILD_COUNT] = {0, 0, 0};
    int remaining = CHILD_COUNT;

    setbuf(stdout, NULL);

    for (int i = 0; i < CHILD_COUNT; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            return 1;
        }

        if (pid == 0) {
            printf("Child %d started with PID %d.\n", i + 1, getpid());

            if (i == 0) {
                sleep(2);
                printf("Child 1 completed normally.\n");
                _exit(0);
            } else if (i == 1) {
                sleep(4);
                printf("Child 2 completed normally.\n");
                _exit(0);
            } else {
                signal(SIGTERM, SIG_IGN);
                printf("Child 3 is simulating an unresponsive process.\n");
                while (1) {
                    sleep(1);
                }
            }
        }

        children[i] = pid;
        printf("Parent created child %d with PID %d.\n", i + 1, pid);
    }

    for (int elapsed = 0; remaining > 0; elapsed++) {
        for (int i = 0; i < CHILD_COUNT; i++) {
            if (finished[i]) {
                continue;
            }

            int status;
            pid_t result = waitpid(children[i], &status, WNOHANG);

            if (result == children[i]) {
                finished[i] = 1;
                remaining--;

                if (WIFEXITED(status)) {
                    printf("Parent collected child %d. Exit status: %d.\n",
                           i + 1, WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf("Parent collected child %d after signal %d.\n",
                           i + 1, WTERMSIG(status));
                }
            } else if (result < 0) {
                perror("waitpid failed");
                finished[i] = 1;
                remaining--;
            }
        }

        if (elapsed == 5 && !finished[2]) {
            printf("Child 3 did not respond. Parent sends SIGTERM.\n");
            kill(children[2], SIGTERM);
        }

        if (elapsed == 7 && !finished[2]) {
            printf("Child 3 still did not stop. Parent sends SIGKILL.\n");
            kill(children[2], SIGKILL);
        }

        if (remaining > 0) {
            sleep(1);
        }
    }

    printf("All child processes were collected. No zombie remains.\n");
    return 0;
}
