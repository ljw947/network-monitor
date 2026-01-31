#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include <linux/netlink.h>
#include <linux/rtnetlink.h>

#include "network.h"

bool VERBOSE = false;

void process_cmdline_args(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0) {
            VERBOSE = true;
        }
    }
}

int main(int argc, char *argv[]) {
    process_cmdline_args(argc, argv);

    int nl_socket_fd = create_socket();

    if (nl_socket_fd < 0) {
        return 1;
    }

    struct sockaddr_nl nl_socket_addr;
    if (setup_socket(nl_socket_fd, &nl_socket_addr) < 0) {
        close(nl_socket_fd);
        return 1;
    }

    if (VERBOSE) {
        printf("Netlink socket fd : %d\n", nl_socket_fd);
        printf("Netlink socket bound to PID : %d\n", nl_socket_addr.nl_pid);
    }

    if (get_links(nl_socket_fd, &nl_socket_addr) < 0) {
        printf("Failed to get links\n");
        return 1;
    }

    close(nl_socket_fd);
    return 0;
}
