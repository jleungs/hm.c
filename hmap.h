/*
 * single header file hash map, without dynamic allocation
 */
#include <stddef.h>
#include <stdint.h>
/* maximum number of chars in key */
#define MAX_KEY     256
/* CHANGE THIS.
 * Maximum number of buckets 
 * The size, in bytes, of all values in buckets
 */
#define MAX_BUCKETS 256
#define VAL_SIZE    8

#define BASIS       0x811c9dc5
#define PRIME       0x01000193

struct hmap_s {
    size_t size;
    unsigned char buckets[MAX_BUCKETS][VAL_SIZE];
} hmap_init = {0};
typedef struct hmap_s Hmap;

/*
 * Fowler–Noll–Vo. FNV-1a hashing - 32bit
 */
size_t
_hash(const char *str)
{
    int i;
    size_t hash = BASIS;

    for (i=0; i < MAX_KEY && str[i] != '\0'; ++i) {
        hash ^= str[i];
        hash *= PRIME;
    }
    /* quicker modulus, but require 2^n */
    return hash & (MAX_BUCKETS - 1);
}

int
hput(Hmap *m, const char *key, unsigned char *val)
{
    int i;
    size_t idx = _hash(key);

    m->size++;
    for (i=0; i < VAL_SIZE && val[i] != '\0'; i++)
        m->buckets[idx][i] = val[i];

    return 0;
}

unsigned char *
hget(Hmap *m, const char *key)
{
    return m->buckets[_hash(key)];
}
