struct E { int len; int w[31]; };
struct PakFile { char hdr[0x20]; E ent[1]; };
struct Hdr { int f0; int count; };
extern "C" E *func_088E1394(E *);
extern "C" int func_088E14D0(char *, Hdr *, E *, int);
extern "C" char *func_088E1538(char *base, Hdr *h, int idx)
{
    int len;
    char *ptr;
    if (base && idx >= 0 && idx < h->count) {
        int sum = 0;
        int i = 0;
        for (; i < idx; i++) {
            E e;
            func_088E1394(&e);
            if (!func_088E14D0(base, h, &e, i)) return 0;
            sum += e.len;
        }
        int off = h->count * 128 + 0x20;
        len = sum;
        ptr = base + off;
        return len + ptr;
    }
    return 0;
}
