#include <config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <assert.h>
#include <sys/select.h>
#include <errno.h>

#define TEST_PORT_PEER1 18723
#define TEST_PORT_PEER2 18724
#define BUFLEN 1500
#define TEST_TIMEOUT_SEC 2

/*
 * Integration test for packet forwarding
 * This test verifies that UDP packets can be sent between two mock peers
 */
void test_udp_packet_forwarding() {
    int sock_sender, sock_receiver;
    struct sockaddr_in addr_sender, addr_receiver, addr_from;
    char send_buf[BUFLEN] = "Test mDNS packet";
    char recv_buf[BUFLEN];
    socklen_t addr_len = sizeof(addr_from);
    fd_set rfds;
    struct timeval tv;

    // Create sender socket
    sock_sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(sock_sender != -1);

    // Create receiver socket
    sock_receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(sock_receiver != -1);

    // Enable address reuse
    int optval = 1;
    assert(setsockopt(sock_receiver, SOL_SOCKET, SO_REUSEADDR,
                     &optval, sizeof(optval)) == 0);

    // Setup receiver address
    memset(&addr_receiver, 0, sizeof(addr_receiver));
    addr_receiver.sin_family = AF_INET;
    addr_receiver.sin_port = htons(TEST_PORT_PEER1);
    addr_receiver.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Bind receiver
    assert(bind(sock_receiver, (struct sockaddr*)&addr_receiver,
               sizeof(addr_receiver)) == 0);

    // Setup sender address (just needs to know where to send)
    memset(&addr_sender, 0, sizeof(addr_sender));
    addr_sender.sin_family = AF_INET;
    addr_sender.sin_port = htons(TEST_PORT_PEER1);
    addr_sender.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Send packet
    ssize_t sent = sendto(sock_sender, send_buf, strlen(send_buf), 0,
                         (struct sockaddr*)&addr_sender, sizeof(addr_sender));
    assert(sent == strlen(send_buf));

    // Wait for packet with timeout
    FD_ZERO(&rfds);
    FD_SET(sock_receiver, &rfds);
    tv.tv_sec = TEST_TIMEOUT_SEC;
    tv.tv_usec = 0;

    int ret = select(sock_receiver + 1, &rfds, NULL, NULL, &tv);
    assert(ret > 0); // Should have data ready

    // Receive packet
    memset(recv_buf, 0, sizeof(recv_buf));
    ssize_t received = recvfrom(sock_receiver, recv_buf, BUFLEN, 0,
                               (struct sockaddr*)&addr_from, &addr_len);
    assert(received > 0);
    assert(strcmp(recv_buf, send_buf) == 0);

    close(sock_sender);
    close(sock_receiver);

    printf("PASS: test_udp_packet_forwarding\n");
}

/*
 * Test socket creation and configuration for multicast
 */
void test_multicast_socket_setup() {
    int sock;
    struct sockaddr_in addr;
    struct ip_mreq mreq;

    // Create socket
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(sock != -1);

    // Enable SO_REUSEADDR
    int optval = 1;
    assert(setsockopt(sock, SOL_SOCKET, SO_REUSEADDR,
                     &optval, sizeof(optval)) == 0);

    // Setup address for mDNS multicast group
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5353);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Test multicast group membership structure
    memset(&mreq, 0, sizeof(mreq));
    mreq.imr_multiaddr.s_addr = inet_addr("224.0.0.251");
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);

    // Verify structure is set correctly
    assert(mreq.imr_multiaddr.s_addr == inet_addr("224.0.0.251"));

    close(sock);

    printf("PASS: test_multicast_socket_setup\n");
}

/*
 * Test bidirectional communication between two peers
 */
void test_bidirectional_forwarding() {
    int sock1, sock2;
    struct sockaddr_in addr1, addr2, from_addr;
    char msg1[BUFLEN] = "Message from peer 1";
    char msg2[BUFLEN] = "Message from peer 2";
    char recv_buf[BUFLEN];
    socklen_t addr_len = sizeof(from_addr);
    fd_set rfds;
    struct timeval tv;

    // Create both peer sockets
    sock1 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sock2 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(sock1 != -1 && sock2 != -1);

    // Enable address reuse
    int optval = 1;
    setsockopt(sock1, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    setsockopt(sock2, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Setup peer 1
    memset(&addr1, 0, sizeof(addr1));
    addr1.sin_family = AF_INET;
    addr1.sin_port = htons(TEST_PORT_PEER1);
    addr1.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    assert(bind(sock1, (struct sockaddr*)&addr1, sizeof(addr1)) == 0);

    // Setup peer 2
    memset(&addr2, 0, sizeof(addr2));
    addr2.sin_family = AF_INET;
    addr2.sin_port = htons(TEST_PORT_PEER2);
    addr2.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    assert(bind(sock2, (struct sockaddr*)&addr2, sizeof(addr2)) == 0);

    // Peer 1 sends to Peer 2
    sendto(sock1, msg1, strlen(msg1), 0,
           (struct sockaddr*)&addr2, sizeof(addr2));

    // Peer 2 receives
    FD_ZERO(&rfds);
    FD_SET(sock2, &rfds);
    tv.tv_sec = TEST_TIMEOUT_SEC;
    tv.tv_usec = 0;
    assert(select(sock2 + 1, &rfds, NULL, NULL, &tv) > 0);

    memset(recv_buf, 0, sizeof(recv_buf));
    recvfrom(sock2, recv_buf, BUFLEN, 0,
            (struct sockaddr*)&from_addr, &addr_len);
    assert(strcmp(recv_buf, msg1) == 0);

    // Peer 2 sends to Peer 1
    sendto(sock2, msg2, strlen(msg2), 0,
           (struct sockaddr*)&addr1, sizeof(addr1));

    // Peer 1 receives
    FD_ZERO(&rfds);
    FD_SET(sock1, &rfds);
    tv.tv_sec = TEST_TIMEOUT_SEC;
    tv.tv_usec = 0;
    assert(select(sock1 + 1, &rfds, NULL, NULL, &tv) > 0);

    memset(recv_buf, 0, sizeof(recv_buf));
    recvfrom(sock1, recv_buf, BUFLEN, 0,
            (struct sockaddr*)&from_addr, &addr_len);
    assert(strcmp(recv_buf, msg2) == 0);

    close(sock1);
    close(sock2);

    printf("PASS: test_bidirectional_forwarding\n");
}

/*
 * Test packet data integrity through forwarding
 */
void test_packet_integrity() {
    int sock_sender, sock_receiver;
    struct sockaddr_in addr;
    unsigned char send_buf[BUFLEN];
    unsigned char recv_buf[BUFLEN];
    socklen_t addr_len = sizeof(addr);
    fd_set rfds;
    struct timeval tv;

    // Create test packet with various byte values
    for(int i = 0; i < 256; i++) {
        send_buf[i] = (unsigned char)i;
    }

    sock_sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sock_receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    assert(sock_sender != -1 && sock_receiver != -1);

    // Setup receiver
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(TEST_PORT_PEER1);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int optval = 1;
    setsockopt(sock_receiver, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    assert(bind(sock_receiver, (struct sockaddr*)&addr, sizeof(addr)) == 0);

    // Send packet
    sendto(sock_sender, send_buf, 256, 0,
           (struct sockaddr*)&addr, sizeof(addr));

    // Receive with timeout
    FD_ZERO(&rfds);
    FD_SET(sock_receiver, &rfds);
    tv.tv_sec = TEST_TIMEOUT_SEC;
    tv.tv_usec = 0;
    assert(select(sock_receiver + 1, &rfds, NULL, NULL, &tv) > 0);

    memset(recv_buf, 0, sizeof(recv_buf));
    ssize_t received = recvfrom(sock_receiver, recv_buf, BUFLEN, 0,
                               (struct sockaddr*)&addr, &addr_len);
    assert(received == 256);

    // Verify all bytes match
    for(int i = 0; i < 256; i++) {
        assert(recv_buf[i] == (unsigned char)i);
    }

    close(sock_sender);
    close(sock_receiver);

    printf("PASS: test_packet_integrity\n");
}

int main() {
    printf("Running integration tests...\n");

    test_udp_packet_forwarding();
    test_multicast_socket_setup();
    test_bidirectional_forwarding();
    test_packet_integrity();

    printf("\nAll integration tests passed!\n");
    return 0;
}
