extern "C" {
extern const char D_089A84C8[1];
extern const char *D_089BE5A8;
void AnimArcHeader_Ctor(void *);
int AnimArc_ReadHeader(void *, void *);
void AnimArcHeader_Dtor(void *, int);
void *AnimArc_GetEntryData(void *, void *, int);
void MaterialAnim_SetData(void *, void *);
void MaterialAnim_SetFlag(void *, const char *);
void MaterialAnim_Ctor(void *);
void *CharaAnimPaks_New(unsigned int);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, unsigned int, int, int, const char *, int);
}

struct Arc {
    int a, b, c;
};

extern "C" Arc *func_0898854C(char *, int, int, void (*)(void *), int);
extern "C" int g_ArrayHeaderSize;
extern "C" Arc *func_089884F8(int, int, void (*)(void *), int, void *(*)(unsigned int), int, int);

inline void *New(unsigned int z)
{
    return Heap_NewOrFail(Heap_Get(3), z, 0x25, 0x10, D_089A84C8, 0x9D);
}

inline Arc *NewRows(int m)
{
    Arc *r = 0;
    int n = m;
    char *A = (char *)New(n * 0xC + g_ArrayHeaderSize);
    if (A)
        r = func_0898854C(A + g_ArrayHeaderSize, n, 0xC, MaterialAnim_Ctor, 0);
    return r;
}

struct S {
    void *ar;
    Arc *rows;
    int n;
};

struct Dir {
    int f0, n;
    int v[6];

    Dir() { AnimArcHeader_Ctor(this); }

    ~Dir() { AnimArcHeader_Dtor(this, 2); }
};

extern "C" void CharaAnimPaks_Load(S *s, void *ar, unsigned char pooled)
{
    if (!ar)
        return;
    Dir d;
    if (!AnimArc_ReadHeader(ar, &d))
        return;
    if (d.n <= 0)
        return;
    if (pooled)
        s->rows = NewRows(d.n);
    else
        s->rows = func_089884F8(d.n, 0xC, MaterialAnim_Ctor, 0, CharaAnimPaks_New, 0, 0);
    if (!s->rows)
        return;
    s->n = d.n;
    s->ar = ar;
    for (int i = 0; i < s->n; i++) {
        void *e = AnimArc_GetEntryData(ar, &d, i);
        MaterialAnim_SetData(&s->rows[i], e);
        MaterialAnim_SetFlag(&s->rows[i], D_089BE5A8);
    }
}
