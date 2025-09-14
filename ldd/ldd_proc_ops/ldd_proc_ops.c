#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_AUTHOR("Rakuram. E");
MODULE_DESCRIPTION("Write a kernel module that uses the proc_ops functionality");
MODULE_LICENSE("Dual MIT/GPT");
MODULE_VERSION("0.1");

static struct proc_dir_entry *custom_proc_entry;

ssize_t ldd_proc_ops_read(struct file* file_pointer, 
                          char *user_space_buffer, 
                          size_t count, 
                          loff_t* offset);
                          
// Define the read function for the proc file.
// This function is called when the proc file is read.
ssize_t ldd_proc_ops_read(struct file* file_pointer, 
                          char *user_space_buffer, 
                          size_t count, 
                          loff_t* offset) {
    printk("ldd_proc_ops_read: entry\n");

    // in memory, `A` `c` `k` `e` `d` `\n` `\0`
    char msg[] = "Acked\n"; 
    size_t len = strlen(msg);
    int result;
    

    if (*offset >= len) {
        // if offset is greater than the length of the message, 
        // return 0 to indicate EOF
        return 0;
    }

    printk("ldd_proc_ops_read: copying %zu bytes to user space\n", len);
    
    // copy_to_user(dest, src, no_of_bytes);
    result = copy_to_user(user_space_buffer, msg, len);
    *offset += len; // update the offset

    // 2nd time reading will return 0. So, this exit message will not execute.
    printk("ldd_proc_ops_read: exit\n");
    
    // return the number of bytes read, instead of 0.
    return len;
}

// register the function pointer in the proc_ops structure.
struct proc_ops driver_proc_ops = {
    .proc_read = ldd_proc_ops_read
};

// Module initialization function
static int __init ldd_proc_ops_init(void)
{
    printk(KERN_INFO "ldd_proc_ops_init: entry\n");

    // struct proc_dir_entry *proc_create(const char *name, umode_t mode, struct proc_dir_entry *parent, const struct proc_ops *proc_ops);
    custom_proc_entry = proc_create("pyjama_driver", 
                              0, 
                              NULL, 
                              &driver_proc_ops);
    printk("ldd_proc_ops_init: exit\n");

    return 0;
}

// Module cleanup function
static void __exit ldd_proc_ops_exit(void)
{
    printk("ldd_proc_ops_exit: entry\n");

    proc_remove(custom_proc_entry);

    printk("ldd_proc_ops_exit: exit\n");
}




// I assume this is to register the function call as a function pointer.
module_init(ldd_proc_ops_init);
module_exit(ldd_proc_ops_exit);
