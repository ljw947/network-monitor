#include <errno.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "network.h"

int create_socket() {
    int netlink_socket_fd =
        socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);

    if (netlink_socket_fd < 0) {
        printf("%s", strerror(errno));
        return netlink_socket_fd;
    }

    return netlink_socket_fd;
}

int setup_socket(int netlink_socket_fd,
                 struct sockaddr_nl *netlink_socket_addr) {
    int snd_buf_size = 32768; // 32 KB
    if (setsockopt(netlink_socket_fd, SOL_SOCKET, SO_SNDBUF, &snd_buf_size,
                   sizeof(snd_buf_size)) < 0) {
        printf("setting send buffer failed: %s", strerror(errno));
        return -1;
    }

    int rcv_buf_size = 1048576; // 1024 KB
    if (setsockopt(netlink_socket_fd, SOL_SOCKET, SO_RCVBUF, &rcv_buf_size,
                   sizeof(snd_buf_size)) < 0) {
        printf("setting receive buffer failed: %s", strerror(errno));
        return -1;
    }

    socklen_t addr_len = sizeof(*netlink_socket_addr);
    netlink_socket_addr->nl_family = AF_NETLINK;
    netlink_socket_addr->nl_pid = getpid(); // Use process ID as the port ID
    netlink_socket_addr->nl_groups = 0;     // No multicast groups (initially)

    if (bind(netlink_socket_fd, (struct sockaddr *)netlink_socket_addr,
             addr_len) < 0) {
        printf("binding netlink socket failed: %s", strerror(errno));
        return -1;
    }

    if (getsockname(netlink_socket_fd, (struct sockaddr *)netlink_socket_addr,
                    &addr_len) < 0) {
        printf("getsockname failed: %s", strerror(errno));
        return -1;
    }

    int strict_check = 1;
    if (setsockopt(netlink_socket_fd, SOL_NETLINK, NETLINK_GET_STRICT_CHK,
                   &strict_check, sizeof(strict_check)) < 0) {
        printf("setting strict check failed: %s", strerror(errno));
        return -1;
    }

    return 0;
}

int get_links(int netlink_socket_fd, struct sockaddr_nl *netlink_socket_addr) {
    struct nlmsghdr *nlh;
    char send_buffer[4096];
    char recv_buffer[4096];

    memset(send_buffer, 0, sizeof(send_buffer));
    nlh = (struct nlmsghdr *)send_buffer;
    nlh->nlmsg_len = NLMSG_LENGTH(0);
    nlh->nlmsg_type = RTM_GETLINK;
    nlh->nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    nlh->nlmsg_seq = 1;
    nlh->nlmsg_pid = netlink_socket_addr->nl_pid;

    socklen_t addr_len = sizeof(*netlink_socket_addr);
    ssize_t sent_bytes =
        sendto(netlink_socket_fd, nlh, nlh->nlmsg_len, 0,
               (struct sockaddr *)netlink_socket_addr, addr_len);

    if (sent_bytes < 0) {
        printf("sendto failed: %s\n", strerror(errno));
        return 1;
    }

    ssize_t recv_bytes = recvmsg(netlink_socket_fd, &recv_buffer, 0);

    return 0;
}