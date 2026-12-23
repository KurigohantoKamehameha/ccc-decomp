struct O { int a[4]; unsigned char b[4]; int f14; int f18; unsigned char f1C; };
extern "C" void GalleryTexList_Clear(O *o){ for (unsigned int i = 0; i < 4; i++) o->a[i] = -1; for (unsigned int i = 0; i < 4; i++) o->b[i] = 0; o->f1C = 0; o->f14 = 0; o->f18 = 0; }
