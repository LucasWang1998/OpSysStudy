#include <linux/init.h>
#include <linux/module.h>
#include <linux/jiffies.h>
#include <linux/timekeeping.h>

static unsigned long start_time; // For saving jiffies
static ktime_t start_boottime; // For saving get_boottime

MODULE_LICENSE("Dual BSD/GPL");
static int hello_init(void)
{
	start_time = jiffies;
	start_boottime = ktime_get_boottime();
	// HZ is frequency, # of ticks per second, HZ = 1 second / tick duration
	// therefore tick time in ms is timer interval = 1000 ms / HZ
	unsigned long tick_time = 1000 / HZ;
	printk(KERN_ALERT "Hello, world, the Tick Time in ms is: %lu ms.\n", tick_time);
	return 0;
}
static void hello_exit(void)
{
	// Time change = # tick * tick time, thus = # tick * 1000 / HZ
	unsigned long  tick_passed = jiffies - start_time;
	unsigned long time_passed_tick = tick_passed * 1000 / HZ;
	// Time change = ktime_t change, ktime_t is in nano second so 1 ms : 1,000,000 nanosecond
	ktime_t ns_passed = ktime_get_boottime() - start_boottime;
	unsigned long long time_passed_kt = ns_passed / 1000000;
	
	printk(KERN_ALERT "Goodbye, cruel world, time difference in ms between insert and remove of mod is:\n"
		"a) %lu ms calculated with jiffies\n"
		"b) %llu ms calculated with ktime_t\n", 
		time_passed_tick, time_passed_kt);
}
module_init(hello_init);
module_exit(hello_exit);
