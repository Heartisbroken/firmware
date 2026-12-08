/* ispbin.c - set Ingenic ISP default tuning bin path */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <linux/videodev2.h>

#ifndef BASE_VIDIOC_PRIVATE
#define BASE_VIDIOC_PRIVATE 192
#endif
#ifndef VIDIOC_SET_DEFAULT_BIN_PATH
#define VIDIOC_SET_DEFAULT_BIN_PATH _IOWR('V', BASE_VIDIOC_PRIVATE + 7, int)
#endif

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "/etc/sensor/mis4001-t31.bin";
    const char *dev  = (argc > 2) ? argv[2] : "/dev/isp-m0";
    int fd, ret;

    fd = open(dev, O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "ispbin: open %s: %s\n", dev, strerror(errno));
        return 1;
    }
    ret = ioctl(fd, VIDIOC_SET_DEFAULT_BIN_PATH, path);
    if (ret < 0) {
        fprintf(stderr, "ispbin: ioctl: %s\n", strerror(errno));
        close(fd);
        return 2;
    }
    close(fd);
    fprintf(stderr, "ispbin: default bin path = %s\n", path);
    return 0;
}