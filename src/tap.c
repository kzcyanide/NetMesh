#include "tap.h"
#include "unistd.h"
#include "stdio.h"
#include "string.h"
#include "fcntl.h"
#include "stdlib.h"
#include "sys/ioctl.h"
#include "linux/if.h"
#include "linux/if_tun.h"

static int tun_fd;
static char* dev;

static int tun_alloc(char *dev)
{
    struct ifreq ifr;
    int fd, err;

    if( (fd = open("/dev/net/tap", O_RDWR)) < 0 ) {
        perror("Cannot open TUN/TAP dev\n"
                    "Make sure one exists with "
                    "'$ mknod /dev/net/tap c 10 200'");
        exit(1);
    }

    memset(&ifr, 0, sizeof(ifr));

    /* Flags: IFF_TUN   - TUN device (no Ethernet headers)
     *        IFF_TAP   - TAP device
     *
     *        IFF_NO_PI - Do not provide packet information
     */
    ifr.ifr_flags = IFF_TAP | IFF_NO_PI;
    if( *dev ) {
        strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    }

    if( (err = ioctl(fd, TUNSETIFF, (void *) &ifr)) < 0 ){
        perror("ERR: Could not ioctl tun");
        close(fd);
        return err;
    }

    strcpy(dev, ifr.ifr_name);
    return fd;
}

int tun_read(char* buf, int len){
    return read(tun_fd, buf, len);
}

int tun_wirte(char *buf, int len){
    return write(tun_fd, buf, len);
}

void tun_init(){
    dev = calloc(10,1);
    tun_fd = tun_alloc(dev);
}

void free_tun(){
    free(dev);
}
