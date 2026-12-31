// The two xxHash functions, by which texture packs name the pictures they replace.
#ifndef PORT_HASH_H
#define PORT_HASH_H

#include <stddef.h>
#include <stdint.h>

uint32_t Hash_Make32(const void *data, size_t size, uint32_t seed);
uint64_t Hash_Make64(const void *data, size_t size, uint64_t seed);

#endif
