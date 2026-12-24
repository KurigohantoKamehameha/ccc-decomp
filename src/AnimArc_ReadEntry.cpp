struct P {
    int a, b;
};

struct B80 {
    P e[16];
};

struct Blk {
    int pad[8];
    B80 b[1];
};

struct R8 {
    int a;
    int n;
    int w[6];
};

extern "C" int AnimArc_ReadEntry(Blk *b, R8 *r, B80 *out, int idx)
{
    if (b && idx >= 0 && idx < r->n) {
        B80 *blocks = b->b;
        *out = blocks[idx];
        return 1;
    }
    return 0;
}
