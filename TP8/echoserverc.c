/*
 * echoserveri.c - An iterative echo server
 */

#include "csapp.h"

#define MAX_NAME_LEN 256

void echo(int connfd);

void childHandler(int sig){
    while (waitpid(-1, 0, WNOHANG) != 0)
    {
        
    }
    
}

/* 
 * Note that this code only works with IPv4 addresses
 * (IPv6 is not supported)
 */
int main(int argc, char **argv)
{
    int listenfd, connfd, port;
    socklen_t clientlen;
    struct sockaddr_in clientaddr;
    char client_ip_string[INET_ADDRSTRLEN];
    char client_hostname[MAX_NAME_LEN];
    
    if (argc != 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        exit(0);
    }
    port = atoi(argv[1]);
    
    clientlen = (socklen_t)sizeof(clientaddr);

    Signal(SIGCHLD, childHandler);

    listenfd = Open_listenfd(port);
    while (1) {
        
        connfd = Accept(listenfd, (SA *)&clientaddr, &clientlen);
        getsockname(connfd, (SA *) &clientaddr, &clientlen);
        printf("numero de port distant : %d\n", ntohs(clientaddr.sin_port));

        /* determine the name of the client */
        Getnameinfo((SA *) &clientaddr, clientlen,
                    client_hostname, MAX_NAME_LEN, 0, 0, 0);
        
        /* determine the textual representation of the client's IP address */
        Inet_ntop(AF_INET, &clientaddr.sin_addr, client_ip_string,
                  INET_ADDRSTRLEN);
        
        printf("server connected to %s (%s)\n", client_hostname,
               client_ip_string);

        int pid = fork();
        
        if(pid == 0){
            echo(connfd);
            Close(connfd);
        }
    }

    exit(0);
}

