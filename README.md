# FairCore: Fair Share CPU Scheduler

This repository contains a modified **Linux 2.4.27 kernel** that implements a **Fair Share Scheduling** algorithm for an Operating Systems project at Yeditepe University[cite: 9]. 

Unlike the standard Linux scheduler that allocates CPU time per individual process, this modification ensures that CPU time is distributed equally among active users based on their User ID (UID)[cite: 2, 9]. This prevents scenarios where a single user can monopolize the CPU by spawning a large number of processes[cite: 9].

## Key Features

*   **Kernel-Level Modifications:** The core scheduling logic within `kernel/sched.c` has been updated with a custom `fair_share_goodness()` function to dynamically scale process weights based on the total number of running processes owned by that user[cite: 3, 9].
*   **Custom System Call:** A new system call, `sys_set_fair_share` (syscall #260), has been integrated into `kernel/sys.c` and `arch/i386/kernel/entry.S`[cite: 5, 9, 10]. This allows toggling the fair-share scheduling mode on or off dynamically from user space[cite: 6, 9].
*   **Accurate User-Space Measurement:** Includes a testing suite (`tester.c`) that utilizes `getitimer(ITIMER_VIRTUAL)` to accurately measure and log the actual CPU time consumed by simulated users, rather than relying on unreliable wall-clock time[cite: 6, 9].
*   **Kernel Space Instrumentation:** A loadable kernel module (`measure_module.c`) tracks context switch distributions among users by inspecting the exported `user_schedule_counts` array and prints the data directly to the kernel ring buffer (`dmesg`)[cite: 2, 9].

## Project Structure

*   `sched.c` & `sched.h`: Core scheduler modifications and global flags[cite: 3, 4, 9].
*   `sys.c` & `entry.S`: Implementation and registration of the new system call[cite: 5, 9, 10].
*   `unistd.h`: User-space export of the custom system call[cite: 7, 9].
*   `measure_module.c`: Loadable kernel module for inspecting scheduling data[cite: 2, 9].
*   `tester.c`: Multi-process workload generator for evaluating the scheduler's fairness[cite: 6, 9].
