#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("Usage : <Destination_IP> <Message> %s\n", argv[0]);
        return 1;
    }

    char *dest_ip = argv[1];
    char *message = argv[2];

    printf("Destination IP %s\n", dest_ip);
    printf("Message : %s\n",message);

    // creating raw socket

    int sockfd;

    sockfd = socket(AF_INET,SOCK_RAW,IPPROTO_RAW);
    if(sockfd < 0){
        perror("Socket creation failed");
        return 1;
    }

    printf("Raw Socket Created Successfully\n");

    int one = 1;

    if(setsockopt(sockfd,IPPROTO_IP,IP_HDRINCL,&one,sizeof(one)) < 0){
        perror("Error setting up IP_HDRINCL");
        close(sockfd);
        return 1;
    }

    printf("IP_HDRINCL Enabled Successfully\n");

    close(sockfd);
    return 0;
}