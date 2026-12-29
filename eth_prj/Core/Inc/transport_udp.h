#ifndef TRANSPORT_UDP_H
#define TRANSPORT_UDP_H


#include "embedkit.h"

/// @brief Initializes the UDP transport layer
void transport_udp_init(transport_t *t, uint16_t port);

#endif // TRANSPORT_UDP_H