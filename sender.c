#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>

#define PACKET_SIZE 4096

void hex_dump(char *buffer,int len){
    printf("\n Hex dump:\n");
    for(int i = 0;i<len;i++){
        printf("%02x ", (unsigned char)buffer[i]);
        if((i+1) % 16 == 0) printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]){

    // if(argc != 3){
    //     printf("Usage : <Destination_IP> <Message> %s\n", argv[0]);
    //     return 1;
    // }

    //  === fixed ====
    // char *dest_ip = argv[1];
    // char *message = argv[2];

    // printf("Destination IP %s\n", dest_ip);
    // printf("Message : %s\n",message);

    // === flexible CLI system ====
    char *src_ip = "1.2.3.4";
    char *dest_ip = NULL;
    char *message = "hello";
    int ttl = 64;
    int protocol = IPPROTO_TCP;

    for(int i = 1;i<argc;i++){
        if(strcmp(argv[i], "--src") == 0 && i+1 < argc){
            src_ip = argv[++i];
        }else if(strcmp(argv[i], "--dst") == 0 && i+1 < argc){
            dest_ip = argv[++i];
        }else if(strcmp(argv[i], "--ttl") == 0 && i+1 < argc){
            ttl = atoi(argv[++i]);
        }else if(strcmp(argv[i], "--proto") == 0 && i+1 < argc){
            protocol = atoi(argv[++i]);
        }else if(strcmp(argv[i], "--msg") == 0 && i+1 < argc){
            message = argv[++i];
        }
    }

    if(dest_ip == NULL){
        printf("Usage : ./sender --dest <IP> [--src <IP>] [--ttl <num>] [--proto <num>] [--msg <TEXT>]\n");
        return 1;
    }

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
    ip->ttl = ttl;
    ip->protocol = protocol; // payload must be treated as tcp
    ip->check = 0;
    ip->saddr = inet_addr(src_ip);
    ip->daddr = inet_addr(dest_ip);

    char *payload = buffer + (ip->ihl * 4);

    // too big message crash - prevent
    if(strlen(message) > 4000){
        printf("Message too large\n");
        return 1;
    }

    strcpy(payload,message);

    int payload_len = strlen(message);
    int packet_len = (ip->ihl * 4) + payload_len;

    ip->tot_len = htons(packet_len);

    printf("Payload added (%d bytes)\n", payload_len);
    printf("Total Packet size : %d bytes\n", packet_len);

    printf("Ip Header Constructed Successfully\n");

    // debugging packet 
    
    hex_dump(buffer,packet_len);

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

    // logging
    printf("\n==Packet Info== \n");
    printf("Source IP : %s\n", src_ip);
    printf("Destination IP : %s\n", dest_ip);
    printf("TTL : %d\n", ttl);
    printf("Protocol : %d\n",protocol);
    printf("Payload %s\n", message);
    printf("==============\n");

    close(sockfd);
    return 0;
}