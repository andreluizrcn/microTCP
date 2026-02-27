# microTCP

A micro user-space TCP/IP stack implementation for educational purposes to understand the inner workings of network protocols.

## Overview

This project demonstrates a bare-bones implementation of core network protocols including Ethernet framing, ARP, IP, and TCP. It's designed as a learning tool to understand how packets travel through the network stack.

## Architecture

The stack implements:
- **Ethernet** - Frame handling and MAC addressing
- **ARP** - IP to MAC address resolution
- **IP** - Packet routing and fragmentation
- **TCP** - State machine, flow control, and congestion control

## Features

-  Ethernet frame parsing/construction
-  ARP cache management
-  IP header handling with checksum (RFC 1071)
-  TCP state machine (CLOSED → ESTABLISHED)
-  Basic packet injection capabilities
-  Zero external dependencies


## Core Components

### Protocol Headers
```c
struct eth_hdr {     // 14 bytes
    uint8_t dst[6];  // Destination MAC
    uint8_t src[6];  // Source MAC
    uint16_t type;   // Protocol type
};

struct ip_hdr {       // 20 bytes
    uint8_t ver_ihl; // Version + header length
    uint8_t tos;     // Type of service
    uint16_t len;    // Total length
    // ... see source
};

struct tcp_hdr {      // 20 bytes
    uint16_t src_port; // Source port
    uint16_t dst_port; // Destination port
    uint32_t seq;      // Sequence number
    // ... see source
};
```

### TCP State Machine
```
CLOSED → SYN_SENT → SYN_RCVD → ESTABLISHED → FIN_WAIT → CLOSED
```

### Sample Output
```
USER-SPACE TCP/IP STACK
=======================
Ethernet header: 14 bytes
IP header:       20 bytes
TCP header:      20 bytes
Total headers:   54 bytes

ARP cache: 192.168.1.1 @ 00:00:00:00:00:00

TCP handshake:
CLOSED -> SYN_SENT (seq=1000) -> SYN_RCVD (ack=1001) -> ESTABLISHED

IP checksum: 0x8c47

Core protocols implemented: ARP, IP, TCP
```

**Keywords:** TCP/IP, networking, C programming, systems programming, network protocols, educational

---

*Built to understand, not for production use.*
