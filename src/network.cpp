#include <cerrno>
#include <cstring>
#include <iostream>

#include <sys/socket.h>
#include <unistd.h>

#include "network.h"

int create_socket() {
    int netlink_socket_fd =
        socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);

    if (netlink_socket_fd < 0) {
        std::cerr << std::strerror(errno) << std::endl;
        return netlink_socket_fd;
    }

    return netlink_socket_fd;
}

int setup_socket(int netlink_socket_fd,
                 struct sockaddr_nl &netlink_socket_addr) {
    int snd_buf_size = 32768; // 32 KB
    if (setsockopt(netlink_socket_fd, SOL_SOCKET, SO_SNDBUF, &snd_buf_size,
                   static_cast<socklen_t>(sizeof(snd_buf_size))) < 0) {
        std::cerr << "setting send buffer failed: " << std::strerror(errno)
                  << std::endl;
        return -1;
    }

    int rcv_buf_size = 1048576; // 1024 KB
    if (setsockopt(netlink_socket_fd, SOL_SOCKET, SO_RCVBUF, &rcv_buf_size,
                   static_cast<socklen_t>(sizeof(snd_buf_size))) < 0) {
        std::cerr << "setting receive buffer failed: " << std::strerror(errno)
                  << std::endl;
        return -1;
    }

    std::memset(&netlink_socket_addr, 0, sizeof(netlink_socket_addr));
    netlink_socket_addr.nl_family = AF_NETLINK;
    netlink_socket_addr.nl_pid = getpid(); // Use process ID as the port ID
    netlink_socket_addr.nl_groups = 0;     // No multicast groups (initially)

    if (bind(netlink_socket_fd, (struct sockaddr *)&netlink_socket_addr,
             sizeof(netlink_socket_addr)) < 0) {
        std::cerr << "binding netlink socket failed: " << std::strerror(errno)
                  << std::endl;
        return -1;
    }

    socklen_t addr_len = static_cast<socklen_t>(sizeof(netlink_socket_addr));
    if (getsockname(netlink_socket_fd, (struct sockaddr *)&netlink_socket_addr,
                    &addr_len) < 0) {
        std::cerr << "getsockname failed: " << std::strerror(errno)
                  << std::endl;
        return -1;
    }

    int strict_check = 1;
    if (setsockopt(netlink_socket_fd, SOL_NETLINK, NETLINK_GET_STRICT_CHK,
                   &strict_check, sizeof(strict_check)) < 0) {
        std::cerr << "setting strict check failed: " << std::strerror(errno)
                  << std::endl;
        return -1;
    }

    return 0;
}