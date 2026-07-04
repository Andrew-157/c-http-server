#include <unistd.h>

#include "create_listening_socket.h"

#define MAX_EVENTS 10
#define PORT "8080"

int main() {

    int listen_sock = create_listening_socket(PORT);
    close(listen_sock);

}
