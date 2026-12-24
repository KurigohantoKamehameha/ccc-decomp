#include "game/palette.h"
#include "game/tex_ref.h"
#include "game/texture.h"
struct ActorTextures;
extern "C" {
struct Img;
struct Pal;

struct Set {
    int id;
    int count;
    TexRef *items;
    void *data;
};

struct Pal {
    int a[4];
    char *data;
};

struct Img {
    int imageCount, paletteCount;
    TexImage *image;
    Palette *palette;
    TexImage recs[1];
};

extern int g_ArrayHeaderSize;
void *Heap3_NewArrayTagged(unsigned, int);
void *func_0898854C(char *, int, int, TexRef *(*)(TexRef *), int);
void *__vec_new(void *, int, int, TexRef *(*)(TexRef *));
TexRef *TexRef_Ctor(TexRef *);
void *PackFile_Load(const char *, int, int, int, int, int, unsigned char);
int PackFile_GetCount(void *);
Img *PackFile_GetData(void *, int);
void Palette_ClearKeyColor(void *, int, int, int);
}

inline TexRef *NewItems(int n)
{
    TexRef *r = 0;
    int s = n;
    void *p = Heap3_NewArrayTagged(s * sizeof(TexRef) + g_ArrayHeaderSize, 1);
    if (p)
        r = (TexRef *)func_0898854C((char *)p + g_ArrayHeaderSize, s, sizeof(TexRef), TexRef_Ctor, 0);
    return r;
}

extern "C" void *TexPack_Load(const char *name, ActorTextures *actorTextures, unsigned char tmp)
{
    Set *set = (Set *)actorTextures;
    void *buf;
    int n, i, j;
    if (tmp)
        buf = PackFile_Load(name, 0, 0, -1, 0, 0, tmp);
    else
        buf = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
    if (!buf)
        return 0;
    n = PackFile_GetCount(buf);
    if (tmp)
        set->items = NewItems(n);
    else
        set->items = (TexRef *)__vec_new(0, n, sizeof(TexRef), TexRef_Ctor);
    for (i = 0; i < n; i++) {
        Img *m = PackFile_GetData(buf, i);
        if (m) {
            TexImage *a = m->recs;
            char *p = (char *)(a + m->imageCount);
            for (j = 0; j < m->imageCount; j++) {
                a[j].data = p;
                p += a[j].size;
            }
            Palette *b = (Palette *)p;
            p = (char *)(b + m->paletteCount);
            for (int r = 0; r < m->paletteCount; r++) {
                b[r].colors = (void *)p;
                p += b[r].size;
            }
            if (a->flags & 1) {
                Pal *q = (Pal *)p;
                p += sizeof(Pal);
                q->data = p;
                a->palette = q;
            }
            int k = 0;
            short *c = 0;
            int e = 0;
            switch (b->format) {
            case 3: {
                unsigned char *d = (unsigned char *)((char *)b->colors);
                e = b->count;
                for (j = 0; j < e; j++, d += 4, e = b->count) {
                    if (d[0] == 0 && d[1] == 0xFF && d[2] == 0)
                        *(int *)d = 0;
                }
                break;
            }
            case 1:
                c = (short *)((char *)b->colors);
                e = b->count;
                for (k = 0; k < e; c++, k++, e = b->count) {
                    if ((unsigned short)*c == 0x83E0)
                        *c = 0;
                }
                break;
            case 0:
                c = (short *)((char *)b->colors);
                for (k = 0; k < b->count; c++, k++) {
                    if ((unsigned short)*c == 0x7E0)
                        *c = 0;
                }
                break;
            case 2: {
                int q;
                e = b->count;
                short *s = (short *)((char *)b->colors);
                for (q = 0; q < e; q++, s++, e = b->count) {
                    if ((unsigned short)*s == 0xF0F0)
                        *s = 0;
                }
                break;
            }
            }
            Palette_ClearKeyColor(b, 0, 0xFF, 0);
            m->image = a;
            m->palette = b;
            set->items[i].width = m->image->width;
            set->items[i].height = m->image->height;
            set->items[i].halfWidth = set->items[i].width >> 1;
            set->items[i].halfHeight = set->items[i].height >> 1;
            set->items[i].flags = 4;
            set->items[i].texture = m;
        }
    }
    set->count = n;
    set->data = buf;
    set->id = -1;
    return set;
}
