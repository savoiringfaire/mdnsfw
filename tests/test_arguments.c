#include <config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../src/arguments.h"

/* Test basic argument parsing */
void test_parse_basic_arguments() {
    char *argv[] = {"mdnsfw", "192.168.1.1", "192.168.2.1"};
    int argc = 3;
    arguments args;

    parse_arguments(argc, argv, &args);

    assert(strcmp(args.local_ip, "192.168.1.1") == 0);
    assert(strcmp(args.peer_ip, "192.168.2.1") == 0);
    assert(args.peer_port == 8723);  /* default port */
    assert(args.local_port == 8723); /* default port */
    assert(args.silent == 0);
    assert(args.verbose == 0);

    printf("PASS: test_parse_basic_arguments\n");
}

/* Test custom port arguments */
void test_parse_custom_ports() {
    char *argv[] = {"mdnsfw", "-p", "9000", "-l", "9001", "10.0.0.1", "10.0.0.2"};
    int argc = 7;
    arguments args;

    parse_arguments(argc, argv, &args);

    assert(strcmp(args.local_ip, "10.0.0.1") == 0);
    assert(strcmp(args.peer_ip, "10.0.0.2") == 0);
    assert(args.peer_port == 9000);
    assert(args.local_port == 9001);

    printf("PASS: test_parse_custom_ports\n");
}

/* Test verbose flag */
void test_parse_verbose() {
    char *argv[] = {"mdnsfw", "-v", "127.0.0.1", "127.0.0.2"};
    int argc = 4;
    arguments args;

    parse_arguments(argc, argv, &args);

    assert(args.verbose == 1);
    assert(args.silent == 0);

    printf("PASS: test_parse_verbose\n");
}

/* Test silent flag */
void test_parse_silent() {
    char *argv[] = {"mdnsfw", "-s", "127.0.0.1", "127.0.0.2"};
    int argc = 4;
    arguments args;

    parse_arguments(argc, argv, &args);

    assert(args.silent == 1);
    assert(args.verbose == 0);

    printf("PASS: test_parse_silent\n");
}

int main() {
    printf("Running argument parsing tests...\n");

    test_parse_basic_arguments();
    test_parse_custom_ports();
    test_parse_verbose();
    test_parse_silent();

    printf("\nAll tests passed!\n");
    return 0;
}
