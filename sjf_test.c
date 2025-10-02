#include "types.h"
#include "stat.h"
#include "user.h"

#define NUM_PROCS 3

int
main(void)
{
    int pids[NUM_PROCS];
    int i;

    printf(1, "SJF Scheduler Test Starting...\n");

    for(i = 0; i < NUM_PROCS; i++) {
        pids[i] = fork();

        if(pids[i] == 0) {
            // Child process: simulate different workloads
            volatile int dummy = 0;
            int work = (i + 1) * 20000000; // increasing workload per child

            for(int j = 0; j < work; j++) {
                dummy += j % 10;   // some pointless computation
            }

            printf(1, "Child %d finished (work = %d)\n", getpid(), work);
            exit();
        } else {
            // Parent process: query predicted job length
            int len = sjf_job_length(pids[i]);
            printf(1, "Created child PID %d with predicted job length %d\n", pids[i], len);
        }
    }

    // Parent waits for all children
    for(i = 0; i < NUM_PROCS; i++) {
        wait();
    }

    printf(1, "SJF Scheduler Test Done.\n");
    exit();
}
