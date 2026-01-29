#ifndef TFTP_CLIENT_H
#define TFTP_CLIENT_H

#include <stddef.h>

size_t tftp_build_rrq(char *buffer, const char *filename);

size_t tftp_build_ack(char *buffer, uint16_t block);

size_t tftp_build_wrq(char *buffer, const char *filename);

#endif
