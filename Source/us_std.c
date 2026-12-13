#include <stddef.h>
#include <stdint.h>

#pragma GCC optimize ("no-tree-loop-distribute-patterns")

void us_memcpy(void* destination, const void* source, size_t length)
{
    uint8_t* dst = (uint8_t*)destination;
    const uint8_t* src = (const uint8_t*)source;

    while (length--)
    {
        *dst++ = *src++;
    }
}

void* memcpy(void* destination, const void* source, size_t length)
{
    us_memcpy(destination, source, length);
    return destination;
}

void us_memset(void* destination, uint8_t value, size_t length)
{
    uint8_t* dst = (uint8_t*)destination;

    while (length--)
    {
        *dst++ = value;
    }
}

void* memset(void* destination, int value, size_t length)
{
    us_memset(destination, (uint8_t)value, length);
    return destination;
}

void us_memmove(void* destination, const void* source, size_t length)
{
    uint8_t* dst = (uint8_t*)destination;
    const uint8_t* src = (const uint8_t*)source;

    if ((dst == src) || (length == 0U))
    {
        return;
    }

    if (dst < src)
    {
        while (length--)
        {
            *dst++ = *src++;
        }
    }
    else
    {
        dst += length;
        src += length;
        while (length--)
        {
            *--dst = *--src;
        }
    }
}

void* memmove(void* destination, const void* source, size_t length)
{
    us_memmove(destination, source, length);
    return destination;
}

void* us_memchr(const void* ptr, int value, size_t length)
{
    const uint8_t* p = (const uint8_t*)ptr;
    uint8_t byte = (uint8_t)value;

    while (length--)
    {
        if (*p == byte)
        {
            return (void*)p;
        }
        ++p;
    }

    return 0;
}

void* memchr(const void* ptr, int value, size_t length)
{
    return us_memchr(ptr, value, length);
}
