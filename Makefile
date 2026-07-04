.PHONY: clean

server.out: main.o create_listening_socket.o
	gcc main.o create_listening_socket.o -o server.out

main.o: main.c
	gcc -c -Wall main.c -o main.o

create_listening_socket.o: create_listening_socket.c
	gcc -c -Wall create_listening_socket.c -o create_listening_socket.o

clean:
	rm -vf *.out *.o

