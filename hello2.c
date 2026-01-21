#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include "hello1.h"

MODULE_AUTHOR("IO-24 Student");
MODULE_DESCRIPTION("Lab 5: Hello 2 Module (Caller)");
MODULE_LICENSE("GPL");

// Параметр перенесено сюди
static uint howmany = 1;
module_param(howmany, uint, 0644);
MODULE_PARM_DESC(howmany, "Number of prints");

static int __init hello2_init(void)
{
    int i;

    // Перевірки параметрів (ті самі, що в Лаб 4)
    if (howmany > 10) {
        pr_err("Error: howmany is %d, but must be <= 10\n", howmany);
        return -EINVAL;
    }

    if (howmany == 0 || (howmany >= 5 && howmany <= 10)) {
        pr_warn("Warning: howmany is %d (special range)\n", howmany);
    }

    // Виклик функції з іншого модуля
    for (i = 0; i < howmany; i++) {
        print_hello();
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("Module hello2 unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
