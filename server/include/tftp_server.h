#ifndef TFTP_SERVER_H
#define TFTP_SERVER_H

#include <sys/types.h>
#include <netinet/in.h>

/**
 * Traite une requête TFTP reçue par le serveur
 *
 * @param sock    Socket UDP du serveur (déjà bind)
 * @param buffer  Données reçues
 * @param len     Taille des données reçues
 * @param client  Adresse du client émetteur
 */
void tftp_server_handle(int sock,
                        const char *buffer,
                        ssize_t len,
                        struct sockaddr_in *client);


void tftp_send_error(int sock,
                     struct sockaddr_in *client,
                     uint16_t errcode,
                     const char *errmsg);

#endif /* TFTP_SERVER_H */
