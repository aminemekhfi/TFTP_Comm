#ifndef TFTP_SERVER_H
#define TFTP_SERVER_H

#include <sys/types.h>
#include <netinet/in.h>

void tftp_server_handle(int sock,const char *buffer, ssize_t len, struct sockaddr_in *client);

void tftp_send_error(int sock, struct sockaddr_in *client, uint16_t errcode, const char *errmsg);

#endif 
