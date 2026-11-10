#ifndef GATO_CORE_H
#define GATO_CORE_H

#if defined(__GNUC__) || defined(__clang__)
typedef signed int mac_long;
#else
typedef signed long mac_long;
#endif

int isqrt(int value);
void _SWAP(mac_long *left,mac_long *right);

#endif
