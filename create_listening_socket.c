#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "create_listening_socket.h"


int create_listening_socket(const char *port) {
    struct addrinfo hints, *result, *p;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int gai;
    if ((gai = getaddrinfo(NULL, port, &hints, &result)) != 0) {
	return -1;
    }

    int listener;
    int yes = 1;
    for (p = result; p != NULL; p = p->ai_next) {
	if ((listener = socket(p->ai_family,  p->ai_socktype, p->ai_protocol)) == -1) {
	    continue;
	}

	if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == -1) {
	    close(listener);
	    continue;
	}

	if (bind(listener, p->ai_addr, p->ai_addrlen) == -1) {
	    close(listener);
	    continue;
	}

	break;
    }

    freeaddrinfo(result);

    if (p == NULL)
	return -1;

    return listener;
}
