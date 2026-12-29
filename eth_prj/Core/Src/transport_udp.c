#include "transport_udp.h"
#include "lwip/udp.h"


// static buffer used by the ring buffer to store received UDP data
static uint8_t rx_storage[512];
// ring buffer turns incoming UDP packets into a continuous byte stream
static ringbuf_t rx_rb;
// UDP endpoint used for sending and receiving packets
static struct udp_pcb *pcb;
// remember the last sender, so we know where to send data back
static ip_addr_t peer;
static uint16_t peer_port;

// UDP receives complete packets, but our transport API works with bytes
// so we push every received byte into the ring buffer
static void on_udp(void *arg, struct udp_pcb *upcb, struct pbuf *p,
                   const ip_addr_t *addr, uint16_t port) {

    // remember who sent the packet, so udp_write can reply to them
    peer = *addr;
    peer_port = port;

    // copy all packet bytes into the ring buffer
    // pbuf_get_at handles pbuf chains, so we don't need to access p->payload directly
    for (uint16_t i = 0; i < p->tot_len; i++) {
        ringbuf_push(&rx_rb, pbuf_get_at(p, i));
    }

    // release the received packet buffer, we no longer need it
    pbuf_free(p);
}

static int udp_write(void *ctx, const uint8_t *data, size_t len) {

    // we don't know the destination until we receive at least one UDP packet
    if (peer_port == 0) {
        return -1;
    }

    // allocate a new pbuf to hold the outgoing UDP payload
    struct pbuf *p = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);

    if (p == NULL) {
        return -1;
    }
    // copy application data into the packet buffer
    if (pbuf_take(p, data, len) != ERR_OK) {
        pbuf_free(p);
        return -1;
    }

    // send the packet to the last sender's IP address and UDP port
    err_t err = udp_sendto(pcb, p, &peer, peer_port);
    // release our reference to the buffer after sending
    pbuf_free(p);

    // return number of bytes sent, or -1 if sending failed
    return err == ERR_OK ? (int)len : -1;
}

static int udp_read(void *ctx, uint8_t *buf, size_t len) {
    size_t n = 0;

    // copy bytes from the ring buffer until the requested length is reached
    // or there are no more bytes available
    while (n < len && ringbuf_pop(&rx_rb, &buf[n])) {
        n++;
    }

    // return the number of bytes actually read
    return (int)n;
}

void transport_udp_init(transport_t *t, uint16_t port) {

    // initialize the ring buffer using our static storage (no malloc needed)
    ringbuf_init(&rx_rb, rx_storage, sizeof(rx_storage));
    // expose UDP read/write functions through the generic transport interface
    t->write = udp_write;
    t->read = udp_read;
    t->ctx = NULL;
    // create a new UDP endpoint
    pcb = udp_new();

    if (pcb == NULL) {
        return;
    }
    // bind the endpoint to the selected local UDP port
    // IP_ADDR_ANY means we accept packets sent to any local IP address
    if (udp_bind(pcb, IP_ADDR_ANY, port) != ERR_OK) {
        udp_remove(pcb);
        pcb = NULL;

        return;
    }

    // register the callback called whenever a matching UDP packet is received
    udp_recv(pcb, on_udp, NULL);
}
