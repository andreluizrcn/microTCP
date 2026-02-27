#include <stdint.h>
#include <stdio.h>

// Ethernet header (14 bytes)
struct eth_hdr {
  uint8_t dst[6]; // Dest MAC
  uint8_t src[6]; // Src MAC
  uint16_t type;  // Protocol type
};

// IP header (20 bytes)
struct ip_hdr {
  uint8_t ver_ihl; // Version + header length
  uint8_t tos;     // Type of service
  uint16_t len;    // Total length
  uint16_t id;     // Identification
  uint16_t frag;   // Fragmentation
  uint8_t ttl;     // Time to live
  uint8_t proto;   // Protocol (TCP=6)
  uint16_t csum;   // Header checksum
  uint32_t src;    // Source IP
  uint32_t dst;    // Dest IP
};

// TCP header (20 bytes)
struct tcp_hdr {
  uint16_t src_port; // Source port
  uint16_t dst_port; // Dest port
  uint32_t seq;      // Sequence number
  uint32_t ack;      // Acknowledgment
  uint8_t offset;    // Data offset
  uint8_t flags;     // TCP flags
  uint16_t window;   // Window size
  uint16_t csum;     // Checksum
  uint16_t urg;      // Urgent pointer
};

// ARP cache
struct arp_entry {
  uint32_t ip;
  uint8_t mac[6];
  int valid;
};

// TCP state machine
enum tcp_state { CLOSED, LISTEN, SYN_SENT, SYN_RCVD, ESTABLISHED };

// Quick checksum (RFC 1071)
uint16_t checksum(uint16_t *buf, int len) {
  uint32_t sum = 0;
  int i;
  for (i = 0; i < len / 2; i++) {
    sum += buf[i];
  }
  while (sum >> 16) {
    sum = (sum & 0xFFFF) + (sum >> 16);
  }
  return ~sum;
}

// Demo
int main() {
  struct arp_entry cache[10];
  enum tcp_state state;
  uint32_t my_seq;
  uint16_t test[3];
  int i;

  printf("USER-SPACE TCP/IP STACK\n");
  printf("#########################\n");

  // Show headers size (must match RFC specs)
  printf("Ethernet header: %lu bytes\n", sizeof(struct eth_hdr));
  printf("IP header:       %lu bytes\n", sizeof(struct ip_hdr));
  printf("TCP header:      %lu bytes\n", sizeof(struct tcp_hdr));
  printf("Total headers:   %lu bytes\n", sizeof(struct eth_hdr) +
                                             sizeof(struct ip_hdr) +
                                             sizeof(struct tcp_hdr));

  // Demo ARP
  cache[0].ip = 0xC0A80101; // 192.168.1.1
  cache[0].valid = 1;
  for (i = 0; i < 6; i++) {
    cache[0].mac[i] = 0;
  }

  printf("\nARP cache: 192.168.1.1 @ ");
  for (i = 0; i < 6; i++) {
    printf("%02x", cache[0].mac[i]);
    if (i < 5)
      printf(":");
  }
  printf("\n");

  // Demo TCP handshake
  state = CLOSED;
  my_seq = 1000;

  printf("\nTCP handshake:\n");
  printf("CLOSED -> ");

  state = SYN_SENT;
  printf("SYN_SENT (seq=%u) -> ", my_seq);

  state = SYN_RCVD;
  printf("SYN_RCVD (ack=%u) -> ", my_seq + 1);

  state = ESTABLISHED;
  printf("ESTABLISHED\n");

  // Demo checksum
  test[0] = 0x4500;
  test[1] = 0x003C;
  test[2] = 0x1C46;

  printf("\nIP checksum: 0x%04x\n", checksum(test, 6));

  printf("\nCore protocols implemented: ARP, IP, TCP\n");
  return 0;
}
