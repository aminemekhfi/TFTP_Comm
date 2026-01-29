#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "tftp_server.h"
#include "net_utils.h"

#define SERVER_ROOT "../server_files/"
#define DATA_SIZE 512

void tftp_server_handle(int sock, const char *buffer, ssize_t len, struct sockaddr_in *client)
{
    if (len < 4)
    {
        return;
    }

    uint16_t opcode = ntohs(*(uint16_t *)buffer);

    const char *filename = buffer + 2;
    char path[512];
    snprintf(path, sizeof(path), "%s%s", SERVER_ROOT, filename);

    // ---------------------------------- RRQ ----------------------------------
    if (opcode == 1) 
    {
        printf("RRQ reçue pour fichier: %s\n", filename);

        FILE *f = fopen(path, "rb");
        if (!f) 
        {
            printf("J'ai pas trouvé le fichier cousin\n");
            tftp_send_error(sock, client, 1, "File not found");
            return;
        }


        uint16_t block = 1;
        char data[DATA_SIZE];
        char pkt[4 + DATA_SIZE];
        char ack[4];

        while (1) 
        {
            size_t n = fread(data, 1, DATA_SIZE, f);

            uint16_t op = htons(3);
            uint16_t b  = htons(block);

            memcpy(pkt, &op, 2);
            memcpy(pkt + 2, &b, 2);
            memcpy(pkt + 4, data, n);

            net_sendto(sock, pkt, n + 4, client);
            printf("DATA bloc %d envoyé (%zu octets)\n", block, n);

            struct sockaddr_in from;
            ssize_t r = net_recvfrom_timeout(sock, ack, sizeof(ack), &from, 5);
            if (r < 4) 
            {
                printf("Timeout ACK\n");
                fclose(f);
                return;
            }

            uint16_t ack_op = ntohs(*(uint16_t *)ack);
            uint16_t ack_bl = ntohs(*(uint16_t *)(ack + 2));

            if (ack_op != 4 || ack_bl != block) 
            {
                printf("ACK invalide\n");
                fclose(f);
                return;
            }

            printf("ACK bloc %d reçu\n", block);

            if (n < DATA_SIZE)
            {
                break;
            }
            block++;
        }

        fclose(f);
        printf("Fin du transfert RRQ\n");
        return;
    }

    // ---------------------------------- WRQ ----------------------------------

    if (opcode == 2) 
    {
        printf("WRQ reçue pour fichier: %s\n", filename);

        if (access(path, F_OK) == 0) 
        {
            printf("Fichier déjà existant\n");
            tftp_send_error(sock, client, 6, "File already exists");
            return;
        }

        FILE *f = fopen(path, "wb");
        if (!f) 
        {
            printf("Impossible de créer le fichier\n");
            tftp_send_error(sock, client, 2, "Access violation");
            return;
        }


        // envoyer ACK  0
        char ack[4];
        uint16_t ack_op = htons(4);
        uint16_t ack_bl = htons(0);

        memcpy(ack, &ack_op, 2);
        memcpy(ack + 2, &ack_bl, 2);

        net_sendto(sock, ack, 4, client);
        printf("ACK 0 envoyé\n");

        uint16_t expected_block = 1;

        while (1) 
        {
            char pkt[4 + DATA_SIZE];
            struct sockaddr_in from;

            ssize_t r = net_recvfrom_timeout(sock, pkt, sizeof(pkt), &from, 5);
            if (r < 4) 
            {
                printf("Timeout DATA\n");
                fclose(f);
                return;
            }

            uint16_t data_op = ntohs(*(uint16_t *)pkt);
            uint16_t data_bl = ntohs(*(uint16_t *)(pkt + 2));
            size_t data_len = r - 4;

            if (data_op != 3 || data_bl != expected_block) 
            {
                printf("DATA invalide\n");
                fclose(f);
                return;
            }

            fwrite(pkt + 4, 1, data_len, f);
            printf("DATA bloc %d reçu (%zu octets)\n",
                   data_bl, data_len);

            // envoyer ACK
            ack_bl = htons(data_bl);
            memcpy(ack + 2, &ack_bl, 2);
            net_sendto(sock, ack, 4, client);

            printf("ACK bloc %d envoyé\n", data_bl);

            if (data_len < DATA_SIZE)
            {
                break;
            } 
            expected_block++;
        }

        fclose(f);
        printf("Fin du transfert WRQ\n");
        return;
    }

    printf("Opcode non géré : %d\n", opcode);
}

void tftp_send_error(int sock, struct sockaddr_in *client,uint16_t errcode, const char *errmsg)
{
    char buffer[516];
    size_t len = 0;

    uint16_t op = htons(5);     
    uint16_t ec = htons(errcode);

    memcpy(buffer + len, &op, 2);
    len += 2;

    memcpy(buffer + len, &ec, 2);
    len += 2;

    strcpy(buffer + len, errmsg);
    len += strlen(errmsg) + 1;

    net_sendto(sock, buffer, len, client);
}

