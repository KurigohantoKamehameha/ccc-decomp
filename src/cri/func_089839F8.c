enum Kind { KIND_HEADER, KIND_CONTENT, KIND_TABLE };
#ifdef CCC_BIG_ENDIAN
struct Header { int pad00[8]; long long size0; int pad28[6]; long long size1; int pad48[2]; long long size2; unsigned hash0; unsigned hash1; unsigned hash2; };
#else
struct Header { int pad00[8]; int size0; int pad24[7]; int size1; int pad44[3]; int size2; int f54; unsigned hash0; unsigned hash1; unsigned hash2; };
#endif
extern int func_08980B88(unsigned char *);
extern int D_08A2B7F8;

static inline void decode(unsigned char *data, unsigned size)
{
    unsigned i;
    int key = 0x655F;
    for (i = 0; i < size; i++) {
        *data ^= key;
        key *= 0x4115;
        data++;
    }
}

int func_089839F8(struct Header *header, enum Kind kind, unsigned char *data)
{
    unsigned char *body = data + 0x10;
    unsigned expected, size, hash;
    unsigned char *scan;
    unsigned left;
    switch (kind) {
    case 0:
        size = header->size0;
        expected = header->hash0;
        hash = 0xDEADBEEF;
        break;
    case 1:
        size = header->size1;
        expected = header->hash1;
        hash = 0xBEEFDEAD;
        break;
    case 2:
        size = header->size2;
        expected = header->hash2;
        hash = 0xBEEF00;
        break;
    default:
        return 0;
    }
    if (expected == 0) {
        if (size != 0)
            return -1;
    } else {
        size -= 0x10;
        if (func_08980B88(data) != 0) {
            decode(body, size);
        }
        if (D_08A2B7F8 != 0) {
            scan = body;
            left = size;
            while (left-- != 0)
                hash = hash * 0x301 + *scan++;
            hash = hash != 0 ? ~hash : ~1;
            if (expected != hash)
                return -1;
        }
    }
    return 0;
}
