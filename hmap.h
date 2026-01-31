/*
 * single header file hash map, without dynamic allocation
 */

#include <stddef.h>
#include <stdio.h>
/* maximum number of chars in key */
#define MAX_LOOP    256 

#define BASIS       0x811c9dc5
#define PRIME       0x01000193

typedef struct {
    size_t size;
} Map;


size_t
fnv1a_hash(const char *str, size_t mod)
{
    int i;
    size_t hash = BASIS;

    for (i=0; i < MAX_LOOP && str[i] != '\0'; ++i) {
        hash ^= str[i];
        hash *= PRIME;
    }
    /* quicker modulus, but require mod = 2^n */
    return hash & mod;
}


