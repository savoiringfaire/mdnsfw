#include <config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <assert.h>

/* Test socket creation */
void test_socket_creation() {
    int s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(s != -1);
    close(s);
    printf("PASS: test_socket_creation\n");
}

/* Test socket options can be set */
void test_socket_options() {
    int s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(s != -1);

    int optval = 1;
    int result = setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    assert(result == 0);

    close(s);
    printf("PASS: test_socket_options\n");
}

/* Test sockaddr_in initialization */
void test_sockaddr_initialization() {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(5353);
    addr.sin_addr.s_addr = inet_addr("224.0.0.251");

    assert(addr.sin_family == AF_INET);
    assert(ntohs(addr.sin_port) == 5353);
    assert(addr.sin_addr.s_addr == inet_addr("224.0.0.251"));

    printf("PASS: test_sockaddr_initialization\n");
}

int main() {
    printf("Running socket helper tests...\n");

    test_socket_creation();
    test_socket_options();
    test_sockaddr_initialization();

    printf("\nAll tests passed!\n");
    return 0;
}
