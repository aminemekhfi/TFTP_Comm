#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#include "net_utils.h"

int main(void)
{
    int sock = net_create_udp_socket();
    if(sock < 0)
    {
        perror("socket serveur");
        return 1;
    }

    
}