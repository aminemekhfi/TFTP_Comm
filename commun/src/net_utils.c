#include "net_utils.h"
#include <stdio.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <errno.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <string.h>

int net_create_udp_socket(void)
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock < 1)
    {
        perror("socket(AF_INT, SOCK_DGRAM) à échoué");
        return -1;
    }
    return sock;
}

int net_make_addr(struct sockaddr_in *addr, const char *ip, unsigned short port)
{
    memset(addr, 0, sizeof(*addr));

    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);

    if(inet_pton(AF_INET, ip, &addr->sin_addr) != 1)
    {
        perror("inet_pton échoué");
        return -1;
    }

    return 0;
}

ssize_t net_sendto(int sock, const void *buf, size_t len, const struct sockaddr_in *dest)
{
    ssize_t sent = sendto(sock, buf, len, 0, (const struct sockaddr*) dest, sizeof(*dest));

    if(sent < 0)
    {
        perror("sendto échoué");
        return -1;
    }

    return sent;
}

ssize_t net_recvfrom(int sock, void* buf, size_t len, struct sockaddr_in* from)
{
    socklen_t addrlen = sizeof(*from);

    ssize_t recu = recvfrom(sock, buf, len, 0, (struct sockaddr* )from, &addrlen);

    if(recu < 0)
    {
        perror("recvfrom échoué");
        return -1;
    }

    return recu;
}

int net_recvfrom_timeout(int sock, void* buf, size_t len, struct sockaddr_in* from, int timeout_sec)
{
    fd_set read_fds;
    struct timeval tv;

    FD_ZERO(&read_fds);
    FD_SET(sock, &read_fds);

    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;

    int ret = select(sock + 1, &read_fds, NULL, NULL, &tv);

    if(ret == 0)
    {
        return 0;
    }

    if(ret < 0)
    {
        perror("select échoué");
        return -1;
    }

    return net_recvfrom(sock, buf, len, from);
}
