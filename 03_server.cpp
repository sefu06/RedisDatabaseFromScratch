#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

void do_something(int connfd) {
    char buf[64] = {};
    ssize_t n = read(connfd, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        return;
    }

    printf("client says: %s\n", buf);

    char reply[] = "world";
    write(connfd, reply, strlen(reply));
}

int main() {
    // Step 1: Create socket
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); exit(1); }

    // Step 2: Set SO_REUSEADDR
    int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    // Step 3: Bind
    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Step 4: Listen
    if (listen(fd, SOMAXCONN) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port 1234...\n");

    // Step 5: Accept loop
    while (true) {
        struct sockaddr_in client = {};
        socklen_t len = sizeof(client);

        int connfd = accept(fd, (sockaddr*)&client, &len);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        do_something(connfd);
        close(connfd);
    }

    close(fd);
    return 0;
}