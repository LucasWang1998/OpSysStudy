#include <fcntl.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    // The set size buffer
    char reply[80];

    // struct to store the time from gettime
    struct timespec start;
    struct timespec end;

    // Use Boottime instead of jiffy for comparison
    // Boottime done in user program and store in start timespec
    clock_gettime(CLOCK_BOOTTIME, &start);

    // Open the virtual file
    int fd = open("/dev/lab8", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Read and leave space for null terminator
    ssize_t bytes_read = read(fd, reply, sizeof(reply)-1);
    if (bytes_read < 0) {
        perror("read");
        close(fd);
        return 1;
    }
    // save the end time
    clock_gettime(CLOCK_BOOTTIME, &end);
    close(fd);

    // adds the null terminator
    reply[bytes_read] = '\0';

    // Grab the seconds and nanoseconds from the struct and convert to ms
    double time_passed_kt = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1000000.0;

    // post result
    printf("Reply from /dev/lab8:\n");
    printf("%s", reply);
    printf("Open to first read: %.3f ms "
           "(user-space test program, CLOCK_BOOTTIME)\n",
           time_passed_kt);

}
