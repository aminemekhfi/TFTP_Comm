#ifndef NET_UTILS_H
#define NET_UTILS_H

#include <netinet/in.h>
#include <sys/types.h>

int net_create_udp_socket(void);

int net_make_addr(struct sockaddr_in *addr, const char *ip, unsigned short port);

ssize_t net_sendto(int sock, const void *buf, size_t len, const struct sockaddr_in *dest);

ssize_t net_recvfrom(int sock, void* buf, size_t len, struct sockaddr_in* from);

int net_recvfrom_timeout(int sock, void* buf, size_t len, struct sockaddr_in* from, int timeout_sec);

#endif