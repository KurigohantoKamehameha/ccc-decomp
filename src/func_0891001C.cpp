extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
extern const char D_089BE830[1];
extern void *D_08A29A70[2], *D_08A29A78[2];
extern int D_08ADFB74[2], D_08ADFB7C[2], D_08ADFB88[2];
extern char D_08ADFB70[2], D_08ADFB72[2];
}
inline void *New(unsigned size, int align) { unsigned n = size; return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE830, 0x9D); }
extern "C" int func_0891001C(void) {
    for (int i = 0; i < 2; i++) {
        D_08A29A70[i] = New(0x20002, 0x40);
        D_08A29A78[i] = New(0x8038, 0x10);
    }
    for (int k = 0; k < 2; k++) { D_08ADFB70[k] = 0; D_08ADFB72[k] = 0; D_08ADFB74[k] = 0; D_08ADFB7C[k] = 0; D_08ADFB88[k] = 0; }
    return 0;
}
