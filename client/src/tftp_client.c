#include <string.h>
#include <arpa/inet.h>

#include "tftp_client.h"

size_t tftp_build_rrq(char *buffer, const char *filename)
{
    uint16_t opcode = htons(1); // RRQ

    size_t pos = 0;

    memcpy(buffer + pos, &opcode, 2);
    pos += 2;

    strcpy(buffer + pos, filename);
    pos += strlen(filename) + 1;

    strcpy(buffer + pos, "octet");
    pos += strlen("octet") + 1;

    return pos; // retouuurner taille totale du paquet
}

size_t tftp_build_ack(char *buffer, uint16_t block)
{
    uint16_t opcode = htons(4); 
    uint16_t b = htons(block);

    memcpy(buffer, &opcode, 2);
    memcpy(buffer + 2, &b, 2);

    return 4;
}

size_t tftp_build_wrq(char *buffer, const char *filename)
{
    uint16_t opcode = htons(2); 
    size_t pos = 0;

    memcpy(buffer + pos, &opcode, 2);
    pos += 2;

    strcpy(buffer + pos, filename);
    pos += strlen(filename) + 1;

    strcpy(buffer + pos, "octet");
    pos += strlen("octet") + 1;

    return pos;
}

