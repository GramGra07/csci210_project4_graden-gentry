
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>

struct message {
	char source[50];
	char target[50]; 
	char msg[200]; // message body
};

void terminate(int sig) {
	printf("Exiting....\n");
	fflush(stdout);
	exit(0);
}

int main() {
	int server;
	int target;
	int dummyfd;
	struct message req;
	signal(SIGPIPE,SIG_IGN);
	signal(SIGINT,terminate);
	server = open("/home/grade/serverFIFO",O_RDONLY);
	dummyfd = open("/home/grade/serverFIFO",O_WRONLY);

	while (1) {
		// TODO:
		// read requests from serverFIFO
		ssize_t bytes = read(server, &req, sizeof(struct message));
		printf("Received a request from %s to send the message %s to %s.\n",req.source,req.msg,req.target);

		// TODO:
		// open target FIFO and write the whole message struct to the target FIFO
		// close target FIFO after writing the message

		if (bytes > 0){
			char targetPath[100];
            snprintf(targetPath, sizeof(targetPath), "/home/grade/%s", req.target);
			target = open(targetPath, O_WRONLY);

			if (target != -1){
				write(target, &req, sizeof(struct message));
				close(target);
			}
		}

	}
	close(server);
	close(dummyfd);
	return 0;
}

