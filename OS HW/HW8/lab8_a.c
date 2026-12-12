#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/jiffies.h>

#include <linux/miscdevice.h>

#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/uaccess.h>

static unsigned long start_time; // For saving jiffies
// Removing the boottime counting from lab 3

// For the message as required
static char message[80];
static size_t message_length;

MODULE_LICENSE("Dual BSD/GPL");

// Set up open and closed used for file ops
static int lucas_lab8_open(struct inode *inode, struct file *file)
{
    start_time = jiffies;
    message_length = 0;
    return 0;
}

static ssize_t lucas_lab8_read(struct file *file, char __user *user_buffer, size_t count, loff_t *offset)
{
    size_t bytes_remaining;
    size_t bytes_to_copy;

    if (count == 0)
        return 0;

    if (message_length == 0) {
        // Do the counting of lab3 here instead
        // Time change = # tick * tick time, thus = # tick * 1000 / HZ
        unsigned long tick_passed = jiffies - start_time;
        unsigned long time_passed_tick = tick_passed * 1000 / HZ;

        // Use scnprintf instead of printk for the formatting set size memory
        // Found out that the message is part of the buffer limit too
        // Send the time and the PID as required
        message_length = scnprintf(message, sizeof(message),
                                   "Open to first read: %lu ms (jiffies)\n"
                                   "PID: %d\n",
                                   time_passed_tick,
                                   current->pid);
    }

    // Check for offset
    if (*offset >= (loff_t)message_length)
        return 0;

    // Use the offset to check which byte to copy next
    bytes_remaining = message_length - (size_t)*offset;
    bytes_to_copy = min(count, bytes_remaining);

    // Check for success
    if (copy_to_user(user_buffer, message + *offset, bytes_to_copy))
        return -EFAULT;

    *offset += bytes_to_copy;
    return bytes_to_copy;
}

// Add the release function to the file operations, even if it does nothing
static int lucas_lab8_release(struct inode *inode, struct file *file)
{
    return 0;
}


// Set up who owns file operations
static const struct file_operations lucas_lab8_fops = {
    .owner = THIS_MODULE,
    .open = lucas_lab8_open,
    .read = lucas_lab8_read,
    .release = lucas_lab8_release,
};

// Misc device and where file ops point to
static struct miscdevice lucas_lab8_device = {
    .name = "lab8",
    .fops = &lucas_lab8_fops,
    .minor = MISC_DYNAMIC_MINOR,
};

static int lucas_lab8_init(void)
{
    // register the misc device
    return misc_register(&lucas_lab8_device);
}

static void lucas_lab8_exit(void)
{
    // Clean up on unload
    misc_deregister(&lucas_lab8_device);
}

module_init(lucas_lab8_init);
module_exit(lucas_lab8_exit);
