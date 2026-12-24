extern "C" void GalleryTexList_Clear(void *, int, int, int);

extern "C" void *GalleryTexList_Ctor(void *list, int b, int c, int d)
{
    GalleryTexList_Clear(list, b, c, d);
    return list;
}
