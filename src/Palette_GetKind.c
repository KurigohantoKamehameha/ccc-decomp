typedef struct H { unsigned short a; unsigned short b; } H;
int Palette_GetKind(H *h)
{
    int r = -1;
    if (h) {
        if (h->b == 0x10) {
            switch (h->a) {
            case 0: case 1: case 2: r = 0; break;
            case 3: r = 1; break;
            }
        } else if (h->b == 0x100) {
            switch (h->a) {
            case 0: case 1: case 2: r = 2; break;
            case 3: r = 3; break;
            }
        }
    }
    return r;
}
