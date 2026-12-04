#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

#define HIGH_BYTE_FIRST     0u  /* Big-Endian (NXP MPC5xxx) */
#define LOW_BYTE_FIRST      1u  /* Little-Endian (S32K, AURIX, x86) */

/* Đổi thành HIGH_BYTE_FIRST khi biên dịch cho MPC5xxx */
#define CPU_BYTE_ORDER      LOW_BYTE_FIRST

typedef unsigned char       uint8;
typedef unsigned short      uint16;
typedef unsigned long       uint32;
typedef unsigned char       boolean;

#ifndef TRUE
#define TRUE                1u
#endif
#ifndef FALSE
#define FALSE               0u
#endif

#if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
    #define HTONS(x) ((uint16)(x))
    #define NTOHS(x) ((uint16)(x))
    #define HTONL(x) ((uint32)(x))
    #define NTOHL(x) ((uint32)(x))
#else
    #define HTONS(x) ((uint16)((((uint16)(x) & 0x00FFu) << 8u) | (((uint16)(x) & 0xFF00u) >> 8u)))
    #define NTOHS(x) HTONS(x)
    #define HTONL(x) ((uint32)((((uint32)(x) & 0x000000FFUL) << 24u) | (((uint32)(x) & 0x0000FF00UL) << 8u) | \
                               (((uint32)(x) & 0x00FF0000UL) >> 8u)  | (((uint32)(x) & 0xFF000000UL) >> 24u)))
    #define NTOHL(x) HTONL(x)
#endif

#define MAKE_IPV4(a, b, c, d) HTONL(((uint32)(a) << 24u) | ((uint32)(b) << 16u) | ((uint32)(c) << 8u) | (uint32)(d))

#endif /* PLATFORM_TYPES_H */