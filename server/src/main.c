#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#include <limits.h>

#include "net_utils.h"
#include "tftp_server.h"

#define PORT 12345
#define BUF_SIZE 1024

int main(void)
{
    int sock = net_create_udp_socket();
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serveur;
    memset(&serveur, 0, sizeof(serveur));
    serveur.sin_family = AF_INET;
    serveur.sin_port = htons(PORT);
    serveur.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&serveur, sizeof(serveur)) < 0) {
        perror("bind");
        close(sock);
        return 1;
    }

    char cwd[PATH_MAX];
getcwd(cwd, sizeof(cwd));
printf("📁 CWD serveur = %s\n", cwd);

    printf("📡 Serveur en écoute sur le port %d\n", PORT);


    while (1) {
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        char buffer[BUF_SIZE];

        ssize_t r = recvfrom(sock, buffer, sizeof(buffer), 0,
                             (struct sockaddr *)&client, &len);
        if (r < 0) {
            perror("recvfrom");
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client.sin_addr, ip, sizeof(ip));

        printf("📥 Requête reçue de %s:%d (%ld octets)\n",
               ip,
               ntohs(client.sin_port),
               r);

        tftp_server_handle(sock, buffer, r, &client);
    }
}
