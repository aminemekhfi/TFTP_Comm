#include <stdio.h>
#include <unistd.h>
#include <string.h>

#include "net_utils.h"

int main(void) {
    int sock = net_create_udp_socket();
    if(sock < 0)
    {
        printf("Erreur: impossible de créer le socket UDP\n");
        return 1;
    }

    struct sockaddr_in from;
    struct sockaddr_in serveur;

    net_make_addr(&serveur, "127.0.0.1", 12345);

    const char message[] = "Test UDP";
    char buffer[1024];

    net_sendto(sock, message, strlen(message), &serveur);
    printf("Message envoyé\n");
    
    printf("En attente de la réponse...\n");

    ssize_t r = net_recvfrom_timeout(sock, buffer, sizeof(buffer), &from, 5);

    if(r == 0)
    {
        printf("timeout détecté\n");
    }
    else if(r > 0)
    {
        buffer[r] = '\0';
        printf("Reçu: %s\n", buffer);
    }

    close(sock);
    return 0;
}