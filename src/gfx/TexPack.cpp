#include "game/ref.h"
#include "game/addr.h"
#include "game/heap3_funcs.h"
#include "game/mem_globals.h"
#include "game/pack_file_funcs.h"
#include "game/palette.h"
#include "game/palette_funcs.h"
#include "game/tex_bank.h"
#include "game/tex_data_funcs.h"
#include "game/tex_pack_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/gu.h"

extern "C" {
void *func_0898854C(char *, int, int, TexRef *(*)(TexRef *), int);
void *__vec_new(void *, int, int, TexRef *(*)(TexRef *));
}

struct Pal {
    int a[4];
    REF(char) data;
};

struct Img {
    int imageCount, paletteCount;
    REF(TexImage) image;
    REF(Palette) palette;
    TexImage recs[1];
};

inline TexRef *NewItems(int count)
{
    TexRef *items = 0;
    int s = count;
    void *p = Heap3_NewArrayTagged(s * sizeof(TexRef) + g_ArrayHeaderSize, 1);
    if (p)
        items = (TexRef *)func_0898854C((char *)p + g_ArrayHeaderSize, s, sizeof(TexRef), TexRef_Ctor, 0);
    return items;
}

void *TexPack_Load(const char *name, ActorTextures *actorTextures, unsigned char pooled)
{
    TexBankEntry *set = (TexBankEntry *)actorTextures;
    void *packFile;
    int count, i, j;
    if (pooled)
        packFile = PackFile_Load(name, 0, 0, -1, 0, 0, pooled);
    else
        packFile = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
    if (!packFile)
        return 0;
    count = PackFile_GetCount((ObjFilePack *)packFile);
    if (pooled)
        set->textures = NewItems(count);
    else
        set->textures = (TexRef *)__vec_new(0, count, sizeof(TexRef), TexRef_Ctor);
    for (i = 0; i < count; i++) {
        Img *image = (Img *)PackFile_GetData((ObjFilePack *)packFile, i);
        if (image) {
            TexImage *texImage = image->recs;
            char *cursor = (char *)(texImage + image->imageCount);
            for (j = 0; j < image->imageCount; j++) {
                texImage[j].data = cursor;
                cursor += texImage[j].size;
            }
            Palette *palette = (Palette *)cursor;
            cursor = (char *)(palette + image->paletteCount);
            for (int r = 0; r < image->paletteCount; r++) {
                palette[r].colors = (void *)cursor;
                cursor += palette[r].size;
            }
            if (texImage->flags & TEX_IMAGE_TILED) {
                Pal *palette = (Pal *)cursor;
                cursor += sizeof(Pal);
                palette->data = cursor;
                texImage->palette = palette;
            }
            int k = 0;
            short *c = 0;
            int count = 0;
            switch (palette->format) {
            case GU_FORMAT_8888: {
                unsigned char *d = (unsigned char *)((char *)palette->colors);
                count = palette->count;
                for (j = 0; j < count; j++, d += 4, count = palette->count) {
#ifdef CCC_BIG_ENDIAN
                    if ((*(unsigned int *)d & 0xFFFFFF) == 0xFF00)
#else
                    if (d[0] == 0 && d[1] == 0xFF && d[2] == 0)
#endif
                        *(int *)d = 0;
                }
                break;
            }
            case GU_FORMAT_5551:
                c = (short *)((char *)palette->colors);
                count = palette->count;
                for (k = 0; k < count; c++, k++, count = palette->count) {
                    if ((unsigned short)*c == 0x83E0)
                        *c = 0;
                }
                break;
            case GU_FORMAT_565:
                c = (short *)((char *)palette->colors);
                for (k = 0; k < palette->count; c++, k++) {
                    if ((unsigned short)*c == 0x7E0)
                        *c = 0;
                }
                break;
            case GU_FORMAT_4444: {
                int q;
                count = palette->count;
                short *s = (short *)((char *)palette->colors);
                for (q = 0; q < count; q++, s++, count = palette->count) {
                    if ((unsigned short)*s == 0xF0F0)
                        *s = 0;
                }
                break;
            }
            }
            Palette_ClearKeyColor(palette, 0, 0xFF, 0);
            image->image = texImage;
            image->palette = palette;
            ((TexRef *)set->textures)[i].width = image->image->width;
            ((TexRef *)set->textures)[i].height = image->image->height;
            ((TexRef *)set->textures)[i].halfWidth = ((TexRef *)set->textures)[i].width >> 1;
            ((TexRef *)set->textures)[i].halfHeight = ((TexRef *)set->textures)[i].height >> 1;
            ((TexRef *)set->textures)[i].flags = TEX_REF_TEXTURE;
            ((TexRef *)set->textures)[i].texture = (Texture *)image;
        }
    }
    set->count = count;
    set->file = packFile;
    set->id = -1;
    return set;
}

typedef struct ImageView {
    char p0[0x10];
    int rel;
    char p14[0xC];
} ImageView;

typedef struct PaletteView {
    char p0[0xC];
    int rel;
} PaletteView;

typedef struct TexDataView {
    int imageCount, paletteCount;
    int images, palettes;
} TexDataView;

typedef struct Obj {
    char p0[0x20];
    int hdr;
} Obj;

#define R(p) (p) = (p) ? (p) + (int)&(p) : 0

void TexData_Relocate(void *texData)
{
    PaletteView *b = 0;
    int i;
    TexDataView *header;
    R(((Obj *)texData)->hdr);
    header = (TexDataView *)AS_POINTER(((Obj *)texData)->hdr);
    if (header->imageCount) {
        R(header->images);
        {
            ImageView *a = (ImageView *)AS_POINTER(header->images);
            for (i = 0; i < header->imageCount; i++)
                R(a[i].rel);
        }
    }
    if (header->paletteCount) {
        {
            header->palettes = header->palettes ? header->palettes + (Addr)&header->palettes : 0;
            b = (PaletteView *)AS_POINTER(header->palettes);
            for (i = 0; i < header->paletteCount; i++) {
                R(b[i].rel);
                Palette_ClearKeyColor((Palette *)&b[i], 0, 0xFF, 0);
            }
        }
    }
}
