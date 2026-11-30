#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int pid = getpid();
    //int cpu;
    int duration = 0;
    int pri = 5;
    if (argc > 1) {
        char *s = argv[1];
        pri = 0;
        while (*s >= '0' && *s <= '9') {
            pri = pri * 10 + (*s - '0');
            s++;
        }
        if (pri > 10) pri = 5;
        char *s1 = argv[2];
        duration = 0;
        while (*s1 >= '0' && *s1 <= '9') {
            duration = duration * 10 + (*s1 - '0');
            s1++;
        }
    }

    setpriority(pri);

    // Spread processes across CPUs (0 and 1 for now)
    //setaffinity(pid % 2);

    //cpu = getcpuid();
    printf("[%d] START: pid=%d, pri=%d, cpu - %d \n", pid, pid, pri,pri);

//    uint start = uptime();
    unsigned long long loop_count;
    if (duration == 1) loop_count = 2000000000ULL;
    else if (duration == 2) loop_count = 2500000000ULL;
    else loop_count = 4000000000ULL;
    // CPU hog - print rarely
    for (int i = 0; i < loop_count; i++) {
        if (i % 600000000 == 0 && i > 0) {
            //cpu = getcpuid();
		int x = uptime();
            printf("[%d] RUNNING: pri=%d,cpu =%d\n", pid, pri,x);
        }
    }

  //  uint runtime = uptime() - start;
    printf("[%d] FINISH: pid=%d, pri=%d\n", pid, pid, pri);//, runtime);

    exit(0);
}
