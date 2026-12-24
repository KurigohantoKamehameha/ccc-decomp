struct GalleryScreen;
extern "C" int Gallery_GetEntry(void *, int, int, int);
extern "C" int Gallery_CheckEntryFlags(void *, int);

extern "C" int Gallery_IsEntryUnlocked(GalleryScreen *galleryScreen, int b, int idx, int d)
{
    return Gallery_CheckEntryFlags(galleryScreen, Gallery_GetEntry(galleryScreen, b, idx, d));
}
