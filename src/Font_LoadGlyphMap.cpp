struct H {
    int a, b;
    void *h;
};

extern "C" void *File_Load(const char *, int, int, int, int, int);

extern "C" void Font_LoadGlyphMap(void *hArg, const char *name)
{
    H *h = (H *)hArg;
    h->h = File_Load(name, 0, 0, -1, 0, 0);
}
