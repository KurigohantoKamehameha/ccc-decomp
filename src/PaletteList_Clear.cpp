struct Elem { void *ptr; int type; };
struct Vec { Elem *data; int count; };
extern "C" {
void Palette16x16_Dtor(void *, int);
void Palette16x32_Dtor(void *, int);
void Palette256x16_Dtor(void *, int);
void Palette256x32_Dtor(void *, int);
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void PaletteList_Clear(Vec *);
}
void PaletteList_Clear(Vec *v) {
    int i;
    for (i = v->count - 1; i >= 0; i--) {
        int type = v->data[i].type; void *p = v->data[i].ptr;
        if (p) {
            switch (type) {
            case 0: Palette16x16_Dtor((void *)p, 3); break;
            case 1: Palette16x32_Dtor((void *)p, 3); break;
            case 2: Palette256x16_Dtor((void *)p, 3); break;
            case 3: Palette256x32_Dtor((void *)p, 3); break;
            }
            v->data[i].ptr = 0;
        }
        v->data[i].type = -1;
    }
    if (v->data) { __vec_delete(v->data, -1, 8, 0, 1, 0); v->data = 0; }
    v->count = 0;
}
