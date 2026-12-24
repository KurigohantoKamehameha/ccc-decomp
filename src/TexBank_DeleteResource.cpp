#include "game/texture.h"
#include "game/edram_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct A {
    char pad[0x10];
    void *p;
    char pad1[0xC];
} A;

typedef struct B {
    char pad[0xC];
    void *p;
} B;

void TexBank_DeleteResource(Texture *o)
{
    int i;
    if (o == 0)
        return;
    if (((A *)o->image)) {
        for (i = 0; i < o->imageCount; i++) {
            if (((A *)o->image)[i].p) {
                Edram_Delete(((A *)o->image)[i].p);
                ((A *)o->image)[i].p = 0;
            }
        }
        Edram_Delete(((A *)o->image));
        o->image = 0;
    }
    if (((B *)o->palette)) {
        for (i = 0; i < o->paletteCount; i++) {
            if (((B *)o->palette)[i].p) {
                Edram_Delete(((B *)o->palette)[i].p);
                ((B *)o->palette)[i].p = 0;
            }
        }
        Edram_Delete(((B *)o->palette));
        o->palette = 0;
    }
    Edram_Delete(o);
}
}
