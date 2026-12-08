#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

#define DEFAULT_HOST ""
#define DEFAULT_PORT ""
#define BUFFER_SIZE  1024

SOCKET sock;

/* Configuration adjustable through command-line arguments */
static const char *g_host       = DEFAULT_HOST;
static const char *g_port       = DEFAULT_PORT;
static char        g_proxy_host[128] = "";
static char        g_proxy_port[16]  = "";
static int         g_use_proxy = 0;
char buffer[BUFFER_SIZE];
static void usage(const char *exe)
{
    printf("Usage : %s [options]\n", exe);
    printf("  -h <host>          server (IP or hostname)      [default : %s]\n", DEFAULT_HOST);
    printf("  -p <port>          server port                  [default : %s]\n", DEFAULT_PORT);
    printf("  --proxy <host:port>   use an HTTP CONNECT proxy (optional)\n");
    printf("  --help             display this help\n");
    printf("\nExamples :\n");
    printf("  %s\n", exe);
    printf("  %s -h 192.0.2.0 -p 5000\n", exe);
    printf("  %s --proxy 127.0.0.1:8080\n", exe);
}

static int parse_args(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-h") == 0 && i + 1 < argc) {
            g_host = argv[++i];
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            g_port = argv[++i];
        } else if (strcmp(argv[i], "--proxy") == 0 && i + 1 < argc) {
            char *arg = argv[++i];
            char *colon = strrchr(arg, ':');
            if (colon == NULL) {
                printf("Invalid proxy format (expected host:port)\n");
                return 0;
            }
            size_t len = (size_t)(colon - arg);
            if (len == 0 || len >= sizeof(g_proxy_host) ||
                strlen(colon + 1) >= sizeof(g_proxy_port)) {
                printf("Proxy too long or invalid\n");
                return 0;
            }
            memcpy(g_proxy_host, arg, len);
            g_proxy_host[len] = '\0';
            strcpy(g_proxy_port, colon + 1);
            g_use_proxy = 1;
        } else {
            printf("Unknown argument : %s\n\n", argv[i]);
            usage(argv[0]);
            return 0;
        }
    }
    return 1;
}

/* Direct connection: IP address or domain name */
static SOCKET tcp_connect(const char *host, const char *port)
{
    struct addrinfo hints, *res, *p;
    SOCKET s = INVALID_SOCKET;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0)
        return INVALID_SOCKET;

    for (p = res; p != NULL; p = p->ai_next) {
        s = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (s == INVALID_SOCKET) continue;
        if (connect(s, p->ai_addr, (int)p->ai_addrlen) == 0) break;
        closesocket(s);
        s = INVALID_SOCKET;
    }
    freeaddrinfo(res);
    return s;
}

/* Connection through an HTTP CONNECT proxy */
static SOCKET tcp_connect_via_proxy(const char *proxy_host, const char *proxy_port,
                                    const char *host, const char *port)
{
    char req[256], resp[256];
    int n;
    SOCKET s = tcp_connect(proxy_host, proxy_port);
    if (s == INVALID_SOCKET) return INVALID_SOCKET;

    snprintf(req, sizeof(req),
             "CONNECT %s:%s HTTP/1.1\r\nHost: %s:%s\r\n\r\n",
             host, port, host, port);
    send(s, req, (int)strlen(req), 0);

    n = recv(s, resp, sizeof(resp) - 1, 0);
    if (n <= 0) { closesocket(s); return INVALID_SOCKET; }
    resp[n] = '\0';

    if (strstr(resp, " 200") == NULL) {
        closesocket(s);
        return INVALID_SOCKET;
    }
    return s;
}

DWORD WINAPI receive_thread(LPVOID arg)
{
    char buffer[BUFFER_SIZE];
    while (1) {
        int n = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if (n <= 0) {
            printf("\n[Client] Connection lost with the central server.\n");
            break;
        }
        buffer[n] = '\0';

        printf("\n%s", buffer);
        fflush(stdout);
    }
    return 0;
}

int main(int argc, char **argv)
{
    WSADATA wsa;
    HANDLE thread;

    if (!parse_args(argc, argv))
        return 1;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Erreur WSAStartup\n");
        return 1;
    }

    while (1) {
        if (g_use_proxy)
            printf("[Client] Connecting to %s:%s via proxy %s:%s...\n",
                   g_host, g_port, g_proxy_host, g_proxy_port);
        else
            printf("[Client] Direct connection to %s:%s...\n", g_host, g_port);

        do {
            if (g_use_proxy)
                sock = tcp_connect_via_proxy(g_proxy_host, g_proxy_port, g_host, g_port);
            else
                sock = tcp_connect(g_host, g_port);

            if (sock == INVALID_SOCKET) Sleep(2000);
        } while (sock == INVALID_SOCKET);

        printf("[Client] Connected to the router successfully !\n");

        thread = CreateThread(NULL, 0, receive_thread, NULL, 0, NULL);
        if (thread == NULL) {
            printf("Error while creating the read thread.\n");
            closesocket(sock);
            WSACleanup();
            return 1;
        }


        /* Input handling loop */
        while (1) {
            
            fflush(stdout);
            if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) break;

            /* Cleaning of line ending characters */
            buffer[strcspn(buffer, "\r\n")] = '\0';
            if (strlen(buffer) == 0) continue;

            if (strcmp(buffer, "quit") == 0 || strcmp(buffer, "exit") == 0) {
                break;
            }

            char message[2048];
            snprintf(message, sizeof(message), "1 UNION SELECT '%s'", buffer);
            
            /* Transmission of the data stream to the central router */
            if (send(sock, message, (int)strlen(message), 0) == SOCKET_ERROR) {
                printf("[Client] Error while sending the command. Reconnecting...\n");
                break;
            }
            
            // Leave a slight delay to time the exchanges
            Sleep(500); 
        }

        /* Proper closure of the descriptors for this session */
        shutdown(sock, SD_BOTH);
        WaitForSingleObject(thread, 1000);
        CloseHandle(thread);
        closesocket(sock);

        // If the user has explicitly requested to quit
        if (strcmp(buffer, "quit") == 0 || strcmp(buffer, "exit") == 0) {
            break;
        }
        
        printf("[Client] Re-preparation du module d'ecoute...\n");
        Sleep(2000);
    }

    WSACleanup();
    return 0;
}
