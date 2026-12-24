extern "C" {
extern unsigned char D_08B6B3C8[0x1000];
extern const char D_089BE668[1];
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);

static inline void ReadByte(const unsigned char *p, int *out)
{
    *out = *p;
}

unsigned char *Lz_Decode(unsigned char *src, int size, int *outSize, void *(*create)(int, int), int arg4)
{
    int i, j, k, r, c;
    unsigned int flags;
    int total;
    unsigned char *out, *dst;
    src++;
    size--;
    src++;
    size--;
    src++;
    size--;
    src++;
    size--;
    total = *(int *)src;
    src += 4;
    size -= 4;
    if (create)
        out = (unsigned char *)create(total, 0x10);
    else
        out = (unsigned char *)Heap_NewOrFail(Heap_Get(3), total, 3, 0x10, D_089BE668, 0x3D);
    dst = out;
    for (i = 0; i < 0xFEE; i++)
        D_08B6B3C8[i] = 0;
    r = 0xFEE;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (size == 0)
                break;
            ReadByte(src, &c);
            src++;
            size--;
            flags = c | 0xFF00;
        }
        if (flags & 1) {
            if (size == 0)
                break;
            ReadByte(src, &c);
            src++;
            size--;
            *dst++ = c;
            D_08B6B3C8[r++] = c;
            r &= 0xFFF;
        } else {
            if (size == 0)
                break;
            ReadByte(src, &i);
            src++;
            size--;
            if (size == 0)
                break;
            ReadByte(src, &j);
            src++;
            size--;
            i |= (j & 0xF0) << 4;
            j = (j & 0xF) + 2;
            for (k = 0; k <= j; k++) {
                c = D_08B6B3C8[(i + k) & 0xFFF];
                *dst++ = c;
                D_08B6B3C8[r++] = c;
                r &= 0xFFF;
            }
        }
    }
    if (outSize)
        *outSize = total;
    return out;
}
}
