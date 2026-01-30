#include <cstring>
#include <iostream>
#include <unistd.h>

#include <linux/netlink.h>

#include "network.h"

bool VERBOSE = false;

void process_cmdline_args(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--verbose") == 0 ||
            std::strcmp(argv[i], "-v") == 0) {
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
        std::cout << "Netlink socket fd : " << nl_socket_fd << std::endl;
        std::cout << "Netlink socket bound to PID: " << nl_socket_addr.nl_pid
                  << std::endl;
    }

    close(nl_socket_fd);
    return 0;
}
