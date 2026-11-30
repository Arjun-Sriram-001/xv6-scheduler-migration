#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
    int priorities[] = {6, 0, 0, 4, 0, 6, 5, 5,1,2,3,9};
    int duration[] = {1,3,2,3,1,2,3,1,2,3,1,1};
    uint total_all_runs = 0;

    printf("=== Starting Stress Test (10 rounds) ===\n\n");

    for(int round = 1; round <= 10; round++) {
        uint round_start = uptime();

        printf("--- Round %d ---\n", round);

        // Start 8 processes
        for(int i = 0; i < 12; i++) {
            if(fork() == 0) {                    // Child
                char arg[3];
                arg[0] = '0' + priorities[i];
                arg[1] = 0;
                char dura_arg[3];
                dura_arg[0] = '0' + duration[i];
                dura_arg[1] = 0;
                exec("bench", (char*[]){ "bench", arg,dura_arg, 0 });
                exit(1);
            }
        }

        // Wait for all 8 processes to finish
        for(int i = 0; i < 12; i++) {
            wait(0);
            //printf("Process %d finished\n", pid);
        }

        uint round_end = uptime();
        uint round_time = round_end - round_start;

        printf("Round %d completed in %d ticks (avg per process ≈ %d ticks)\n\n",
               round, round_time, round_time / 12);

        total_all_runs += round_time;
    }

    printf("=== Stress Test Finished ===\n");
    printf("Total time for 10 rounds : %d ticks\n", total_all_runs);
    printf("Average time per round   : %d ticks\n", total_all_runs / 10);
    printf("Average time per process : %d ticks\n", total_all_runs / 120);

    exit(0);
}
