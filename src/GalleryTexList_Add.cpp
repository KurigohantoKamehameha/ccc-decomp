struct S { int a[4]; unsigned char b[4]; unsigned n; };
extern "C" void GalleryTexList_Add(struct S *s, int v, unsigned char b){ unsigned n = s->n; if (n < 4) { s->a[n] = v; s->b[n] = b; s->n = n + 1; } }
