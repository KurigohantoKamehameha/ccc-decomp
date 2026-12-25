#include "game/palette.h"
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/heap3_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/tex_pack_funcs.h"
#include "game/tex_ref_funcs.h"
#include "game/mem_globals.h"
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

void *func_0898854C(char *, int, int, TexRef *(*)(TexRef *), int);
void *__vec_new(void *, int, int, TexRef *(*)(TexRef *));
void Palette_ClearKeyColor(void *, int, int, int);
}

inline TexRef *NewItems(int n)
{
    TexRef *texture = 0;
    int s = n;
    void *p = Heap3_NewArrayTagged(s * sizeof(TexRef) + g_ArrayHeaderSize, 1);
    if (p)
        texture = (TexRef *)func_0898854C((char *)p + g_ArrayHeaderSize, s, sizeof(TexRef), TexRef_Ctor, 0);
    return texture;
}

void *TexPack_Load(const char *name, ActorTextures *actorTextures, unsigned char tmp)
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
    n = PackFile_GetCount((ObjFilePack *)buf);
    if (tmp)
        set->items = NewItems(n);
    else
        set->items = (TexRef *)__vec_new(0, n, sizeof(TexRef), TexRef_Ctor);
    for (i = 0; i < n; i++) {
        Img *image = (Img *)PackFile_GetData((ObjFilePack *)buf, i);
        if (image) {
            TexImage *texImage = image->recs;
            char *p = (char *)(texImage + image->imageCount);
            for (j = 0; j < image->imageCount; j++) {
                texImage[j].data = p;
                p += texImage[j].size;
            }
            Palette *palette = (Palette *)p;
            p = (char *)(palette + image->paletteCount);
            for (int r = 0; r < image->paletteCount; r++) {
                palette[r].colors = (void *)p;
                p += palette[r].size;
            }
            if (texImage->flags & 1) {
                Pal *palette = (Pal *)p;
                p += sizeof(Pal);
                palette->data = p;
                texImage->palette = palette;
            }
            int k = 0;
            short *c = 0;
            int e = 0;
            switch (palette->format) {
            case 3: {
                unsigned char *d = (unsigned char *)((char *)palette->colors);
                e = palette->count;
                for (j = 0; j < e; j++, d += 4, e = palette->count) {
                    if (d[0] == 0 && d[1] == 0xFF && d[2] == 0)
                        *(int *)d = 0;
                }
                break;
            }
            case 1:
                c = (short *)((char *)palette->colors);
                e = palette->count;
                for (k = 0; k < e; c++, k++, e = palette->count) {
                    if ((unsigned short)*c == 0x83E0)
                        *c = 0;
                }
                break;
            case 0:
                c = (short *)((char *)palette->colors);
                for (k = 0; k < palette->count; c++, k++) {
                    if ((unsigned short)*c == 0x7E0)
                        *c = 0;
                }
                break;
            case 2: {
                int q;
                e = palette->count;
                short *s = (short *)((char *)palette->colors);
                for (q = 0; q < e; q++, s++, e = palette->count) {
                    if ((unsigned short)*s == 0xF0F0)
                        *s = 0;
                }
                break;
            }
            }
            Palette_ClearKeyColor(palette, 0, 0xFF, 0);
            image->image = texImage;
            image->palette = palette;
            set->items[i].width = image->image->width;
            set->items[i].height = image->image->height;
            set->items[i].halfWidth = set->items[i].width >> 1;
            set->items[i].halfHeight = set->items[i].height >> 1;
            set->items[i].flags = 4;
            set->items[i].texture = image;
        }
    }
    set->count = n;
    set->data = buf;
    set->id = -1;
    return set;
}
