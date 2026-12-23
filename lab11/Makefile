build:
	gcc -Wall -Wextra server.c -o server
	gcc -Wall -Wextra client.c -o client

debug:
	gcc -g server.c -o server
	gcc -g client.c -o client

memcheck:
	valgrind --leak-check=full --show-leak-kinds=all ./server
	valgrind --leak-check=full --show-leak-kinds=all ./client

clean:
	rm -f server client
