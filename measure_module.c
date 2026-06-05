#define MODULE
#define __KERNEL__

#include <linux/module.h>
#include <linux/kernel.h>
#define user_schedule_counts user_schedule_counts_R__ver_user_schedule_counts
MODULE_LICENSE("GPL");

extern unsigned long user_schedule_counts[2000];

int init_module(void) {
    unsigned long total = 0;
    int i;

    for (i = 1000; i < 2000; i++) {
        total += user_schedule_counts[i];
    }

    printk(KERN_INFO "--- FAIR SHARE SCHEDULER INSPECTION ---\n");
    if (total == 0) {
        printk(KERN_INFO "No scheduling data available yet.\n");
        return 0;
    }

    printk(KERN_INFO "Total Context Switches (Users >= 1000): %lu\n", total);
    printk(KERN_INFO "CPU Distribution:\n");

    for (i = 1000; i < 2000; i++) {
        if (user_schedule_counts[i] > 0) {
            unsigned long share = (user_schedule_counts[i] * 100) / total;
            printk(KERN_INFO " -> User UID [%d] CPU Share: %lu %%\n", i, share);
        }
    }
    printk(KERN_INFO "---------------------------------------\n");

    return 0;
}

void cleanup_module(void) {
    printk(KERN_INFO "Inspection module removed.\n");
}
