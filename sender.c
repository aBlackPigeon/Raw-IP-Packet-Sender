#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>

#define PACKET_SIZE 4096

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

    char buffer[PACKET_SIZE];
    memset(buffer,0,PACKET_SIZE);

    //Map Ip header
    struct iphdr *ip = (struct iphdr*)buffer; // treat first bytes of buffer as ip address

    printf("Buffer Initialised and IP header mapped\n");

    ip->version = 4;
    ip->ihl = 5;
    ip->tos = 0;
    ip->tot_len = 0;
    ip->id = htons(54321);
    ip->frag_off = 0;
    ip->ttl = 64;
    ip->protocol = IPPROTO_TCP; // payload must be treated as tcp
    ip->check = 0;
    ip->saddr = inet_addr("127.0.0.1");
    ip->daddr = inet_addr(dest_ip);

    char *payload = buffer + (ip->ihl * 4);

    strcpy(payload,message);

    int payload_len = strlen(message);
    int packet_len = (ip->ihl * 4) + payload_len;

    ip->tot_len = htons(packet_len);

    printf("Payload added (%d bytes)\n", payload_len);
    printf("Total Packet size : %d bytes\n", packet_len);

    printf("Ip Header Constructed Successfully\n");

    struct sockaddr_in dest;
    dest.sin_family = AF_INET;
    dest.sin_port = htons(0);
    dest.sin_addr.s_addr = inet_addr(dest_ip);

    int sent = sendto(sockfd,buffer,packet_len,0,(struct sockaddr*)&dest,sizeof(dest));

    if(sent < 0){
        perror("sendto failed");
        close(sockfd);
        return 1;
    }

    printf("Packet sent successfully (%d bytes)\n" , sent);

    close(sockfd);
    return 0;
}