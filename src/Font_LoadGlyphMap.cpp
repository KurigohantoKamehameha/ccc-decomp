#include "game/file_funcs.h"
#include "game/font_funcs.h"

struct H {
    int a, b;
    void *h;
};

void Font_LoadGlyphMap(void *hArg, const char *name)
{
    H *h = (H *)hArg;
    h->h = File_Load(name, 0, 0, -1, 0, 0);
}
