#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdint.h>

#include "net_utils.h"
#include "tftp_client.h"

#define BUF_SIZE 516
#define DATA_SIZE 512

#define TIMEOUT_SEC 5
#define MAX_RETRIES 3

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <ip_serveur> <fichier>\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    const char *filename = argv[2];

    int sock = net_create_udp_socket();
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serveur;
    net_make_addr(&serveur, ip, 12345);

    char buffer[BUF_SIZE];

    /* Déterminer RRQ ou WRQ */
    FILE *test = fopen(filename, "rb");
    int is_wrq = (test != NULL);
    if (test) fclose(test);

    /* =========================
       ========= WRQ ===========
       ========================= */
    if (is_wrq) {

        /* Envoyer WRQ */
        size_t req_len = tftp_build_wrq(buffer, filename);
        net_sendto(sock, buffer, req_len, &serveur);
        printf("📤 WRQ envoyée pour '%s'\n", filename);

        /* Attendre ACK(0) */
        struct sockaddr_in from;
        ssize_t r = net_recvfrom_timeout(sock, buffer, sizeof(buffer), &from, TIMEOUT_SEC);
        if (r < 4) {
            printf("❌ Timeout ACK 0\n");
            close(sock);
            return 1;
        }

        uint16_t opcode = ntohs(*(uint16_t *)buffer);
        uint16_t block  = ntohs(*(uint16_t *)(buffer + 2));

        if (opcode != 4 || block != 0) {
            printf("❌ ACK 0 invalide\n");
            close(sock);
            return 1;
        }

        printf("ACK 0 reçu\n");

        /* Ouvrir fichier à envoyer */
        FILE *in = fopen(filename, "rb");
        if (!in) {
            perror("fopen");
            close(sock);
            return 1;
        }

        uint16_t cur_block = 1;
        char data[DATA_SIZE];
        char pkt[4 + DATA_SIZE];

        while (1) {
            size_t n = fread(data, 1, DATA_SIZE, in);

            uint16_t op = htons(3); // DATA
            uint16_t bl = htons(cur_block);

            memcpy(pkt, &op, 2);
            memcpy(pkt + 2, &bl, 2);
            memcpy(pkt + 4, data, n);

            int retries = 0;

            while (retries < MAX_RETRIES) {

                net_sendto(sock, pkt, n + 4, &serveur);
                printf("📤 DATA bloc %d envoyé (tentative %d)\n",
                       cur_block, retries + 1);

                r = net_recvfrom_timeout(sock, buffer,
                                         sizeof(buffer),
                                         &from, TIMEOUT_SEC);

                if (r == 0) {
                    retries++;
                    printf("⏱ Timeout ACK %d, retransmission...\n", cur_block);
                    continue;
                }

                if (r < 4) {
                    retries++;
                    continue;
                }

                opcode = ntohs(*(uint16_t *)buffer);
                block  = ntohs(*(uint16_t *)(buffer + 2));

                if (opcode == 4 && block == cur_block) {
                    printf("ACK bloc %d reçu\n", cur_block);
                    break;
                }
            }

            if (retries == MAX_RETRIES) {
                printf("❌ Échec transfert : ACK %d non reçu\n", cur_block);
                fclose(in);
                close(sock);
                return 1;
            }

            if (n < DATA_SIZE)
                break;

            cur_block++;
        }

        fclose(in);
        printf("✅ Upload terminé\n");
        close(sock);
        return 0;
    }

    /* =========================
       ========= RRQ ===========
       ========================= */
    else {

        /* Envoyer RRQ */
        size_t req_len = tftp_build_rrq(buffer, filename);
        net_sendto(sock, buffer, req_len, &serveur);
        printf("📤 RRQ envoyée pour '%s'\n", filename);

        FILE *out = fopen(filename, "wb");
        if (!out) {
            perror("fopen");
            close(sock);
            return 1;
        }

        while (1) {
            struct sockaddr_in from;
            ssize_t r = net_recvfrom_timeout(sock, buffer,
                                             sizeof(buffer),
                                             &from, TIMEOUT_SEC);

            if (r == 0) {
                printf("⏱ Timeout serveur\n");
                fclose(out);
                remove(filename);
                close(sock);
                return 1;
            }

            if (r < 4) {
                printf("❌ paquet trop court\n");
                break;
            }

            uint16_t opcode = ntohs(*(uint16_t *)buffer);

            if (opcode == 3) {
                uint16_t block = ntohs(*(uint16_t *)(buffer + 2));
                size_t data_len = r - 4;

                printf("📦 DATA bloc %d (%zu octets)\n", block, data_len);
                fwrite(buffer + 4, 1, data_len, out);

                char ack[4];
                size_t ack_len = tftp_build_ack(ack, block);
                net_sendto(sock, ack, ack_len, &from);

                printf("📤 ACK bloc %d envoyé\n", block);

                if (data_len < DATA_SIZE) {
                    printf("✅ Fin de transfert\n");
                    break;
                }

            } else if (opcode == 5) {
                uint16_t errcode = ntohs(*(uint16_t *)(buffer + 2));
                char *errmsg = buffer + 4;

                printf("❌ Erreur TFTP %d : %s\n", errcode, errmsg);
                fclose(out);
                remove(filename);
                close(sock);
                return 1;
            }
        }

        fclose(out);
        printf("💾 Fichier '%s' écrit avec succès\n", filename);
        close(sock);
        return 0;
    }
}
