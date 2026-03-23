#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <cong> <tep_tin_chua_cau_chao> <tep_tin_luu_noi_dung>\n", argv[0]);
        return 1;
    }

    int port = atoi(argv[1]);
    char *greeting_file = argv[2];
    char *output_file = argv[3];

    FILE *fgreet = fopen(greeting_file, "r");
    if (fgreet == NULL) {
        perror("fopen greeting_file");
        return 1;
    }

    char greeting[BUFFER_SIZE];
    if (fgets(greeting, sizeof(greeting), fgreet) == NULL) {
        printf("Khong doc duoc cau chao tu file.\n");
        fclose(fgreet);
        return 1;
    }
    fclose(fgreet);

    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_sock);
        return 1;
    }

    if (listen(server_sock, 5) < 0) {
        perror("listen");
        close(server_sock);
        return 1;
    }

    printf("TCP server dang doi ket noi o cong %d...\n", port);

    while (1) {
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            continue;
        }

        printf("Client connected: %s:%d\n",
               inet_ntoa(client_addr.sin_addr),
               ntohs(client_addr.sin_port));

        send(client_sock, greeting, strlen(greeting), 0);

        FILE *fout = fopen(output_file, "a");
        if (fout == NULL) {
            perror("fopen output_file");
            close(client_sock);
            continue;
        }

        char buffer[BUFFER_SIZE];
        int bytes_received;
        while ((bytes_received = recv(client_sock, buffer, BUFFER_SIZE - 1, 0)) > 0) {
            buffer[bytes_received] = '\0';
            fputs(buffer, fout);
        }

        fclose(fout);
        close(client_sock);
        printf("Da luu noi dung client gui vao %s\n", output_file);
    }

    close(server_sock);
    return 0;
}