#include "gpio_conf.h"

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

#define SYSFS_GPIO_DIR "/sys/class/gpio"

// RZ/Five unique GPIO number calculation
static int rzfive_gpio_number(int port, int pin)
{
    return (port * 8 + pin) + 260;
}

// /sys/class/gpio/P<port>_<pin> path generation
static void rzfive_gpio_path(char *buf, size_t size, int port, int pin)
{
    snprintf(buf, size, SYSFS_GPIO_DIR "/P%d_%d", port, pin);
}

static int write_sysfs(const char *path, const char *value)
{
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror(path);
        return -1;
    }

    if (write(fd, value, strlen(value)) < 0) {
        perror(path);
        close(fd);
        return -1;
    }

    close(fd);
    return 0;
}

int gpio_init(int port, int pin)
{
    char path[128];
    char buf[32];
    struct stat st;

    int gpio = rzfive_gpio_number(port, pin);

    // check exported
    rzfive_gpio_path(path, sizeof(path), port, pin);
    if (stat(path, &st) != 0) {
        // export
        snprintf(buf, sizeof(buf), "%d", gpio);
        if (write_sysfs(SYSFS_GPIO_DIR "/export", buf) < 0) {
            return -1;
        }
        // wait sysfs ready
        usleep(100 * 1000);
    }

    // direction = out
    snprintf(path, sizeof(path),
             SYSFS_GPIO_DIR "/P%d_%d/direction", port, pin);
    if (write_sysfs(path, "out") < 0) {
        return -1;
    }

    // value = 0
    snprintf(path, sizeof(path),
             SYSFS_GPIO_DIR "/P%d_%d/value", port, pin);
    if (write_sysfs(path, "0") < 0) {
        return -1;
    }

    return 0;
}

int gpio_toggle(int port, int pin)
{
    char path[128];
    char value;
    int fd;

    snprintf(path, sizeof(path),
             SYSFS_GPIO_DIR "/P%d_%d/value", port, pin);

    fd = open(path, O_RDWR);
    if (fd < 0) {
        perror(path);
        return -1;
    }

    if (read(fd, &value, 1) != 1) {
        perror("read");
        close(fd);
        return -1;
    }

    lseek(fd, 0, SEEK_SET);

    if (value == '0') {
        write(fd, "1", 1);
    } else {
        write(fd, "0", 1);
    }

    close(fd);
    return 0;
}