#ifndef NETWORK_H
#define NETWORK_H

#include <linux/netlink.h>

int create_socket();
int setup_socket(int netlink_socket_fd,
                 struct sockaddr_nl *netlink_socket_addr);

int get_links(int netlink_socket_fd, struct sockaddr_nl *netlink_socket_addr);

#endif // NETWORK_H