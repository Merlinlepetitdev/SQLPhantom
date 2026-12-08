#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <stdio.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000
#define BUFFER_SIZE 1024

int main(void)
{
    WSADATA wsa;
    SOCKET server, client1 = INVALID_SOCKET, client2 = INVALID_SOCKET;
    struct sockaddr_in addr;
    char buffer[BUFFER_SIZE];

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Erreur WSAStartup\n");
        return 1;
    }

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET) {
        printf("Erreur socket\n");
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR) {
        printf("Erreur bind\n");
        closesocket(server);
        WSACleanup();
        return 1;
    }

    if (listen(server, 2) == SOCKET_ERROR) {
        printf("Erreur listen\n");
        closesocket(server);
        WSACleanup();
        return 1;
    }

    while (1) {
        printf("\n[Routeur] En attente de DEUX connexions...\n");

        // On accepte le premier venu
        client1 = accept(server, NULL, NULL);
        if (client1 == INVALID_SOCKET) continue;
        printf("[Routeur] Premiere connexion etablie (Canal 1).\n");

        // On accepte le deuxième venu 
        client2 = accept(server, NULL, NULL);
        if (client2 == INVALID_SOCKET) {
            closesocket(client1);
            continue;
        }
        printf("[Routeur] Deuxieme connexion etablie (Canal 2).\n");
        printf("[Routeur] Liaison active. Redirection des paquets en cours...\n");

        while (1) {
            fd_set readfds;
            FD_ZERO(&readfds);
            FD_SET(client1, &readfds);
            FD_SET(client2, &readfds);

            if (select(0, &readfds, NULL, NULL, NULL) == SOCKET_ERROR) {
                break;
            }

            // Redirection Canal 1 -> Canal 2
            if (FD_ISSET(client1, &readfds)) {
                int n = recv(client1, buffer, BUFFER_SIZE - 1, 0);
                printf("[DEBUG] recv client1 -> %d\n", n);
                if (n <= 0) break;
                buffer[n] = '\0';
                if (send(client2, buffer, n, 0) == SOCKET_ERROR) break;
            }

            // Redirection Canal 2 -> Canal 1
            if (FD_ISSET(client2, &readfds)) {
                int n = recv(client2, buffer, BUFFER_SIZE - 1, 0);
                printf("[DEBUG] recv client2 -> %d\n", n);
                if (n <= 0) break;
                buffer[n] = '\0';
                if (send(client1, buffer, n, 0) == SOCKET_ERROR) break;
            }
        }

        printf("[Routeur] Liaison rompue. Nettoyage de la session...\n");
        closesocket(client1);
        closesocket(client2);
        Sleep(1000);
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
