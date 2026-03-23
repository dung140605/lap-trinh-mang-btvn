#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dia_chi_ip_server> <cong_server>\n", argv[0]);
        return 1;
    }

    char *server_ip = argv[1];
    int port = atoi(argv[2]);

    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(client_sock);
        return 1;
    }

    if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(client_sock);
        return 1;
    }

    char mssv[50], hoten[100], ngaysinh[20];
    float gpa;

    printf("Nhap MSSV: ");
    fgets(mssv, sizeof(mssv), stdin);
    mssv[strcspn(mssv, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(hoten, sizeof(hoten), stdin);
    hoten[strcspn(hoten, "\n")] = '\0';

    printf("Nhap ngay sinh (YYYY-MM-DD): ");
    fgets(ngaysinh, sizeof(ngaysinh), stdin);
    ngaysinh[strcspn(ngaysinh, "\n")] = '\0';

    printf("Nhap diem trung binh: ");
    scanf("%f", &gpa);

    char data[BUFFER_SIZE];
    snprintf(data, sizeof(data), "%s|%s|%s|%.2f", mssv, hoten, ngaysinh, gpa);

    send(client_sock, data, strlen(data), 0);

    printf("Da gui thong tin sinh vien den server.\n");

    close(client_sock);
    return 0;
}