typedef struct Color { unsigned char r, g, b, a; } Color;
typedef struct Palette { short f00; unsigned short count; int f04, f08; Color *colors; } Palette;
typedef struct Res { int f00, f04, f08; Palette *palette; } Res;
typedef struct Group { int f00, f04, count; } Group;
typedef struct Slot { char pad00[0x18]; } Slot;
typedef struct Entry { int flags; char pad04[0x10]; Group *group; char pad18[0x138]; Slot *slots; char pad154[0x56C]; } Entry;
typedef struct Fade { int f00, f04; Entry *entries; char pad0C[0x168]; int from, to, time, length; unsigned char active; } Fade;
Res *TexRef_GetTexture(Slot *);
static inline int Alpha(int color) { return color >> 24 & 0xFF; }
void BgField_UpdatePaletteFade(Fade *p)
{
    int i, j, k;
    int from, to;
    if (!p->active) return;
    if (p->time >= p->length) {
        p->active = 0;
        return;
    }
    from = p->from;
    to = p->to;
    p->time++;
    for (i = 0; i < 5; i++) {
        Entry *e = &p->entries[i];
        if (e && e->flags & 1) {
            Group *group = e->group;
            Slot *slots = e->slots;
            if (slots) {
                for (j = 0; j < group->count; j++) {
                    Res *r = TexRef_GetTexture(&slots[j]);
                    if (r && r->f04) {
                        Color *c = r->palette->colors;
                        for (k = 0; k < r->palette->count; k++) {
                            c[k].a = (int)((float)(unsigned int)Alpha(from) + (float)(Alpha(to) - Alpha(from)) / (float)p->length * (float)p->time) & 0xFF;
                        }
                    }
                }
            }
        }
    }
}
