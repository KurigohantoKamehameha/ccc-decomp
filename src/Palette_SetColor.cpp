extern "C" {
int Palette_GetColorCount(int);

static __inline int Q(int v, float m)
{
    return (int)(v / 255.0f * m);
}

static __inline unsigned short X1(int r, int g, int b, int a)
{
    int h = Q(r, 31.0f), i = Q(g, 31.0f), j = Q(b, 31.0f);
    return (((a) != 0) & 0x1F) << 15 | (j & 0x1F) << 10 | (i & 0x1F) << 5 | (h & 0x1F);
}

static __inline unsigned short X2(int r, int g, int b, int a)
{
    int h = Q(r, 31.0f), i = Q(g, 63.0f), j = Q(b, 31.0f);
    return (j & 0x1F) << 11 | (i & 0x3F) << 5 | (h & 0x1F);
}

static __inline unsigned short X3(int r, int g, int b, int a)
{
    int h = Q(r, 15.0f), i = Q(g, 15.0f), j = Q(b, 15.0f), k = Q(a, 15.0f);
    return (k & 0xF) << 12 | (j & 0xF) << 8 | (i & 0xF) << 4 | (h & 0xF);
}

static __inline unsigned short Conv(unsigned short c, int fmt, int r, int g, int b, int a)
{
    switch (fmt) {
    case 0:
        c = X1(r, g, b, a);
        break;
    case 1:
        c = X2(r, g, b, a);
        break;
    case 2:
        c = X3(r, g, b, a);
        break;
    }
}

static __inline unsigned X4(int r, int g, int b, int a)
{
    unsigned h = a << 24 | b << 16, l = g << 8 | r;
    return h | l;
}

#define W(p, i, c)                                                                                                     \
    {                                                                                                                  \
        int o = i * 2;                                                                                                 \
        *(unsigned short *)((char *)p + o) = c;                                                                        \
    }

static __inline void Set(void *p, int n, int fmt, int i, int r, int g, int b, int a)
{
    if (i >= 0 && i < n) {
        unsigned short c = *(unsigned short *)p;
        switch (fmt) {
        case 0:
            c = X1(r, g, b, a);
            break;
        case 1:
            c = X2(r, g, b, a);
            break;
        case 2:
            c = X3(r, g, b, a);
            break;
        }
        W(p, i, c);
    }
}

void Palette_SetColor(int psm, int fmt, void *p, int i, int r, int g, int b, int a)
{
    int n = Palette_GetColorCount(psm);
    switch (psm) {
    case 0:
        if (i >= 0 && i < n) {
            unsigned short c = *(unsigned short *)p;
            switch (fmt) {
            case 0:
                c = X1(r, g, b, a);
                break;
            case 1:
                c = X2(r, g, b, a);
                break;
            case 2:
                c = X3(r, g, b, a);
                break;
            }
            W(p, i, c);
        }
        break;
    case 1:
        if (i >= 0 && i < n)
            ((unsigned *)p)[i] = X4(r, g, b, a);
        break;
    case 2:
        if (i >= 0 && i < n) {
            unsigned short c = *(unsigned short *)p;
            switch (fmt) {
            case 0:
                c = X1(r, g, b, a);
                break;
            case 1:
                c = X2(r, g, b, a);
                break;
            case 2:
                c = X3(r, g, b, a);
                break;
            }
            W(p, i, c);
        }
        break;
    case 3:
        if (i >= 0 && i < n)
            ((unsigned *)p)[i] = X4(r, g, b, a);
        break;
    }
}
}
