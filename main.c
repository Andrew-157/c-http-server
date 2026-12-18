#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#include "create_listening_socket.h"

#define MAX_EVENTS 10
#define PORT "8080"
#define BACKLOG 10

int main() {

    int listen_sock = create_listening_socket(PORT);

    if (listen_sock == -1) {
	fprintf(stderr, "Failed to create listening socket\n");
	exit(1);
    }

    if (listen(listen_sock, BACKLOG) == -1) {
	perror("listen");
	exit(1);
    }

    close(listen_sock);

}
