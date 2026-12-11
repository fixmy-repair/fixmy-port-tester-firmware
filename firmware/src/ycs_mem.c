#include <stddef.h>

/* Freestanding C runtime support for the no-libc firmware link. */
void *memset(void *destination, int value, size_t count)
{
    volatile unsigned char *p = (volatile unsigned char *)destination;
    size_t i;
    for (i = 0; i < count; ++i) {
        p[i] = (unsigned char)value;
    }
    return destination;
}
