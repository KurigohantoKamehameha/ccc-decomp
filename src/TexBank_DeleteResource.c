typedef struct A { char pad[0x10]; void *p; char pad1[0xC]; } A;
typedef struct B { char pad[0xC]; void *p; } B;
typedef struct O { int imageCount; int paletteCount; A *images; B *palettes; } O;
void Edram_Delete(void *);
void TexBank_DeleteResource(O *o)
{
    int i;
    if (o == 0) return;
    if (o->images) {
        for (i = 0; i < o->imageCount; i++) {
            if (o->images[i].p) {
                Edram_Delete(o->images[i].p);
                o->images[i].p = 0;
            }
        }
        Edram_Delete(o->images);
        o->images = 0;
    }
    if (o->palettes) {
        for (i = 0; i < o->paletteCount; i++) {
            if (o->palettes[i].p) {
                Edram_Delete(o->palettes[i].p);
                o->palettes[i].p = 0;
            }
        }
        Edram_Delete(o->palettes);
        o->palettes = 0;
    }
    Edram_Delete(o);
}
