extern "C" void GalleryTexList_Clear(void*, int, int, int);
extern "C" void *GalleryTexList_Ctor(void *p, int b, int c, int d)
{
    GalleryTexList_Clear(p, b, c, d);
    return p;
}
