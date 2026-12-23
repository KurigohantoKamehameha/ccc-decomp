extern "C" {

typedef struct Ent6C0 {
    unsigned int f0;
    char pad4[0x90 - 4];
    void *f90;
    char pad94[0x11C - 0x94];
    float f11C;
    char pad120[0x6C0 - 0x120];
} Ent6C0;
typedef struct Mgr5F {
    char pad0[8];
    Ent6C0 *arr;
} Mgr5F;
float Motion_GetLength(void *);
void BgField_SetModelFrame(Mgr5F *m, int idx, int val) {
    Ent6C0 *e = &m->arr[idx];
    if (e != 0 && (e->f0 & 1)) {
        float f = (float)val;
        if (f >= Motion_GetLength(e->f90)) {
            f = Motion_GetLength(e->f90);
        }
        e->f11C = f;
    }
}

}
