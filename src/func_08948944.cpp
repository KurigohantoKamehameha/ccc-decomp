typedef struct Sub {
    char pad00[0xA8];
    int mode;
    char padAC[0x28];
    signed char flags;
} Sub;
typedef struct Obj {
    char pad00[0x23D];
    signed char b0 : 3, drawn : 1, b4 : 4;
    short f23E;
} Obj;
#ifdef __cplusplus
extern "C" {
#endif
int *func_0894D8B0(int);
unsigned char func_08948A84(Obj *, Sub *, int *, int);
unsigned char func_08948CD4(Obj *, Sub *, int *);
unsigned char func_08948BEC(Obj *, Sub *, int *);
unsigned char func_08948D8C(Obj *, Sub *, int *, int);
unsigned char func_08948EB8(Obj *, Sub *, int *, int);
unsigned char func_08948944(Obj *o, Sub *s, int z)
{
    int *a = func_0894D8B0(o->f23E);
    unsigned char r = 0;
    if (!(s->flags & 1)) {
        switch (s->mode) {
        case 0:
        case 4:
        case 6:
            if (!(s->flags & 0x10)) r = func_08948A84(o, s, a, z);
            else r = func_08948CD4(o, s, a);
            break;
        case 2:
            if (!(s->flags & 0x10)) r = func_08948BEC(o, s, a);
            else r = func_08948CD4(o, s, a);
            break;
        case 1:
            r = func_08948D8C(o, s, a, z);
            break;
        case 5:
            r = func_08948EB8(o, s, a, z);
            break;
        case 3:
        case 7:
            break;
        }
        o->drawn = r & 0xFF;
    }
    return r;
}
#ifdef __cplusplus
}
#endif
