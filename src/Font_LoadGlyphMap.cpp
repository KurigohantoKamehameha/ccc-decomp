struct H {
    int a, b;
    void *h;
};

extern "C" void *File_Load(const char *, int, int, int, int, int);

extern "C" void Font_LoadGlyphMap(H *h, const char *name)
{
    h->h = File_Load(name, 0, 0, -1, 0, 0);
}
