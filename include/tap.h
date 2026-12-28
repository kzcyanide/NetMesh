#ifndef __TUNTAP_H
#define __TUNTAP_H
void tun_init();
int tun_read(char* buf, int len);
int tun_wirte(char* buf, int len);
void free_tun();

#endif
