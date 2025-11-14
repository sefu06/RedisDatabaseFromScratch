#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);  // 127.0.0.1

    int rv = connect(fd, (struct sockaddr*)&addr, sizeof(addr));
    if (rv < 0) {
        perror("connect");
        exit(1);
    }

    char msg[] = "hello";
    write(fd, msg, strlen(msg));

    char buf[64] = {};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        exit(1);
    }

    printf("server says: %s\n", buf);
    close(fd);

    return 0;
}
