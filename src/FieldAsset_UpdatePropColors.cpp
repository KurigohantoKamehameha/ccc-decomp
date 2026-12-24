struct FL {
    unsigned f;
};

struct T {
    struct FL *fl;
    char pad[0x6C];
    char m[4];
};

extern "C" int g_PropCount;
extern "C" struct T *PropTable_Get(int);
extern "C" void PaletteAnim_Update(void *);

extern "C" void FieldAsset_UpdatePropColors(void)
{
    for (int i = 0; i < g_PropCount; i++) {
        struct T *t = PropTable_Get(i);
        if (t && (t->fl->f & 0x1000))
            PaletteAnim_Update(t->m);
    }
}
