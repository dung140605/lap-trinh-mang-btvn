#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <cong> <ten_file_log>\n", argv[0]);
        return 1;
    }

    int port = atoi(argv[1]);
    char *log_file = argv[2];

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

    printf("SV server dang doi ket noi o cong %d...\n", port);

    while (1) {
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            continue;
        }

        char buffer[BUFFER_SIZE];
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            close(client_sock);
            continue;
        }
        buffer[bytes_received] = '\0';

        char mssv[50], hoten[100], ngaysinh[20];
        float gpa;

        if (sscanf(buffer, "%49[^|]|%99[^|]|%19[^|]|%f", mssv, hoten, ngaysinh, &gpa) != 4) {
            printf("Du lieu nhan duoc khong hop le.\n");
            close(client_sock);
            continue;
        }

        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        char time_str[64];
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", t);

        char *client_ip = inet_ntoa(client_addr.sin_addr);

        printf("%s %s %s %s %.2f\n", client_ip, time_str, mssv, hoten, gpa);

        FILE *flog = fopen(log_file, "a");
        if (flog == NULL) {
            perror("fopen log_file");
            close(client_sock);
            continue;
        }

        fprintf(flog, "%s %s %s %s %s %.2f\n",
                client_ip, time_str, mssv, hoten, ngaysinh, gpa);
        fclose(flog);

        close(client_sock);
    }

    close(server_sock);
    return 0;
}