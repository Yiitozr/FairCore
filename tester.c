#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <signal.h>

#define __NR_set_fair_share 260

typedef struct {
    int uid;
    int process_count;
    char name[20];
} UserConfig;

int set_fair_share(int enable) {
    return syscall(__NR_set_fair_share, enable);
}

volatile int keep_running = 1;

void stop_handler(int sig) {
    keep_running = 0;
}

void do_heavy_work(int uid, const char* name) {
    struct itimerval it_val, it_rem;
    double consumed_sec;
    FILE *f;
    double x = 1.0;

    it_val.it_value.tv_sec = 1000;
    it_val.it_value.tv_usec = 0;
    it_val.it_interval.tv_sec = 0;
    it_val.it_interval.tv_usec = 0;
    setitimer(ITIMER_VIRTUAL, &it_val, NULL);

    while (keep_running) {
        x = x * 1.000001 + 0.000001; 
    }

    getitimer(ITIMER_VIRTUAL, &it_rem);
    consumed_sec = (1000.0 - it_rem.it_value.tv_sec) - (it_rem.it_value.tv_usec / 1000000.0);

    f = fopen("result.txt", "a");
    if (f != NULL) {
        fprintf(f, "User: %-10s | UID: %d | PID: %d | CPU Time Consumed: %f seconds\n", 
                name, uid, getpid(), consumed_sec);
        fclose(f);
    }
    
    exit(0);
}

int main(int argc, char *argv[]) {
    int enable_mode, i, j, user_count, pid_index;
    pid_t pids[100];
    FILE *f;
    
    UserConfig users[] = {
        {1001, 1, "Mazhar"},
        {1002, 2, "Ozkan"},
        {1003, 4, "Fuat"}
    };

    if (argc < 2) {
        printf("Please use 0 or 1 as an argument\n");
        return 1;
    }

    if ((strcmp(argv[1], "0") != 0) && (strcmp(argv[1], "1") != 0)) {
        printf("Please use 0 or 1 as an argument\n");
        return 1;
    }

    enable_mode = atoi(argv[1]);
    user_count = sizeof(users) / sizeof(UserConfig);
    pid_index = 0;

    printf("Setting Fair Share mode to: %d\n", enable_mode);
    if (set_fair_share(enable_mode) < 0) {
        perror("System Call Failed");
        return 1;
    }

    f = fopen("result.txt", "w");
    if (f != NULL) {
        fprintf(f, "--- EXPERIMENT RESULTS (Mode: %d) ---\n", enable_mode);
        fclose(f);
    }

    system("chmod 777 result.txt 2>/dev/null");

    printf("Starting processes. Experiment will run for 10 seconds...\n");

    for (i = 0; i < user_count; i++) {
        for (j = 0; j < users[i].process_count; j++) {
            pid_t pid = fork();
            if (pid == 0) {
                signal(SIGTERM, stop_handler);
                setuid(users[i].uid);
                do_heavy_work(users[i].uid, users[i].name);
            } else if (pid > 0) {
                pids[pid_index++] = pid;
            }
        }
    }

    sleep(10);

    printf("Time is up! Sending stop signals to all processes to collect data...\n");
    for (i = 0; i < pid_index; i++) {
        kill(pids[i], SIGTERM);
    }

    while(wait(NULL) > 0);

    printf("Experiment finished!\n");
    printf("Use 'cat result.txt' to see the CPU time distribution.\n");

    return 0;
}
