extern "C" {
struct Mo { int f0; char _4[0x1DC]; int f1E0; };
struct Md { int f0; char _4[0xC]; Mo f10; char _1[0x4C]; int f240; char _2[0x20]; int f264; char _3[4]; int f26C, f270, f274; char _5[0x43C]; int f6B4; char _6[8]; };
struct Set { void **items; int f4; void *f8; int fC; };
struct Dir { int n; char e[288][0x30]; char pad[0x208]; };
void *Mem_New(unsigned);
void Mem_Free(void *);
void *func_0898CFF8(void *, const void *, unsigned);
int sprintf(char *, const char *, ...);
void *memset(void *, int, unsigned);
int strcmp(const char *, const char *);
char *strstr(const char *, const char *);
void FieldDirectory_Ctor(Dir *);
void FieldDirectory_Dtor(Dir *, int);
int FieldDirectory_Find(int, Dir *);
void Path_GetDir(char *, char *);
char *Path_GetExt(char *);
void *DesignData_Load(char *);
void *CollisionData_Load(char *, int);
void *CollisionData_NewSeenFlags(void *);
void CollisionGroup_Init(void *);
void CollisionGroup_Add(void *, void *, int, void *);
Set *DungeonMap_Load(char *);
int Field_HasFlag(int);
void *NavGrid_Load(char *);
void Model_Load(Mo *, char *, int, int);
void Model_SetScale(Mo *, float);
void Motion_LoadFile(int *, char *);
void Model_AddMotion(Mo *, int *);
void Model_PlayMotion(Mo *, float, int, int, int, int);
void UvAnimData_LoadFile(int *, char *);
void Model_SetUvAnim(Mo *, int *);
void MaterialAnim_LoadFile(int *, char *);
void Model_SetMaterialAnim(Mo *, int *);
void ColorAnim_Load(int *, char *);
void Model_SetColorAnim(Mo *, int *);
int Treasure_Load(char *);
void *File_Load(char *, int, int, int, int, int);
int Sound_LoadBank(void *, int);
int BustTex_FindIdByPath(char *);
int BustTex_FindVariantByPath(char *);
int DungeonIcon_FindIdByPath(char *);
int Var_Get(int);
int TexBank_Load(char *, int, int);
extern void *g_Sound;
extern char *g_SoundBankFiles[0xF1];
extern const char D_08A200C8[1], D_08A200E0[1], D_08A200E8[1], D_08A200EC[1], D_08A200F0[1], D_08A200FC[1], D_08A20100[1], D_08A20104[1], D_08A20108[1], D_08A20110[1], D_08A20114[1], D_08A2011C[1], D_08A20124[1], D_08A2012C[1], D_08A20130[1], D_08A2013C[1], D_08A20154[1], D_08A20160[1], D_08A20164[1], D_08A1FE54[1], D_08A1FE24[1], D_08A1FE34[1], D_08A20168[1], D_08A20170[1];
}
struct TrueType {};
template<class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template<class T> inline void Construct(T *p, const T &x) { if (p) *p = x; }
template<class T> inline T *Copy(const T *first, const T *last, T *out)
{
    if (last == first) return out;
    unsigned n = (char *)last - (char *)first;
    return (T *)((char *)func_0898CFF8(out, first, n) + n);
}
template<class T> inline T *FillN(T *p, unsigned n, const T &x)
{
    for (; n > 0; --n, ++p) *p = x;
    return p;
}
template<class T> struct Vector {
    T *start, *finish, *eos;
    unsigned size() const { return finish - start; }
    static void Put(T *p) { if (p) Mem_Free(p); }
    static T *Get(unsigned n) { return n ? (T *)Mem_New(n * sizeof(T)) : 0; }
    void Destroy(T *a, T *b, const TrueType &) {}
    void Set(T *a, T *b, T *c) { start = a; finish = b; eos = c; }
    void Clear() { Destroy(start, finish, TrueType()); Put(start); }
    void Overflow(T *pos, const T &x, const TrueType &, const unsigned &fill)
    {
        const unsigned old = size();
        const unsigned len = old + Max(old, fill);
        T *s = Get(len);
        T *f = Copy(start, pos, s);
        f = FillN(f, fill, x);
        Clear();
        Set(s, f, s + len);
    }
    void push_back(const T &x)
    {
        if (finish != eos) { Construct(finish, x); ++finish; }
        else Overflow(finish, x, TrueType(), 1u);
    }
};
struct Obj { int f0, f4; Md *f8; Set *fC; void *f10, *f14, *f18, *f1C; char f20[0x60]; void *f80, *f84; char p88[0x18]; void *fA0; char pA4[0x50]; int fF4, fF8; float fFC, f100; char p104[0x34]; Vector<Md *> f138, f144; char p150[0x18]; Vector<int> f168; char p174[0x28]; int f19C; };
extern "C" {
void BgField_ResetState(Obj *);
void BgField_AddAreaShapes(Obj *);
void BgField_ApplyParam(Obj *, int);
void BgField_LoadParts(Obj *, char *, int);
void BgField_Load(Obj *o, int id)
{
    Dir dir;
    FieldDirectory_Ctor(&dir);
    char path[0x100], base[0x100], file[0x100];
    int i;
    sprintf(path, D_08A200C8, id);
    Path_GetDir(path, base);
    o->f0 = id;
    BgField_ResetState(o);
    if (FieldDirectory_Find(id, &dir)) {
        int nm = 0, n1 = 0, n2 = 0, n3 = 0, n4 = 0;
        int mx = 5;
        for (i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                memset(file, 0, 0xFF);
                sprintf(file, D_08A200E0, base, name);
                if (!strcmp(ext, D_08A200E8)) {
                    o->f80 = DesignData_Load(file);
                    BgField_AddAreaShapes(o);
                } else if (!strcmp(ext, D_08A200EC)) {
                    if (strstr(name, D_08A200F0)) {
                        o->f18 = CollisionData_Load(file, 0);
                        o->f1C = CollisionData_NewSeenFlags(o->f18);
                    } else {
                        o->f14 = CollisionData_Load(file, 0);
                        CollisionGroup_Init(o->f20);
                        CollisionGroup_Add(o->f14, o->f20, 1, 0);
                    }
                } else if (!strcmp(ext, D_08A200FC)) {
                    o->fC = DungeonMap_Load(file);
                    o->fC->f8 = o->f80;
                    if (Field_HasFlag(0x100)) o->fC->fC &= ~2;
                    else o->fC->fC |= 2;
                    o->f4 |= 1;
                } else if (!strcmp(ext, D_08A20100)) {
                    o->f84 = NavGrid_Load(file);
                } else if (!strcmp(ext, D_08A20104) && strstr(name, D_08A20108)) {
                    if (nm <= mx) {
                        Md *d = &o->f8[nm];
                        if (nm == 0) Model_Load(&d->f10, file, 0x12, 0);
                        else Model_Load(&d->f10, file, 2, 0);
                        Model_SetScale(&d->f10, 0.1f);
                        d->f0 |= 1;
                        d->f6B4 = d->f10.f1E0;
                        nm++;
                    }
                } else if (!strcmp(ext, D_08A20110) && strstr(name, D_08A20108)) {
                    if (n2 <= mx) {
                        Md *d = &o->f8[nm - 1];
                        Motion_LoadFile(&d->f26C, file);
                        d->f270 = 0;
                        Model_AddMotion(&d->f10, &d->f26C);
                        Model_PlayMotion(&d->f10, 0.0f, 0, 0, 1, 0);
                        n2++;
                    }
                } else if (!strcmp(ext, D_08A20114) && strstr(name, D_08A20108)) {
                    if (n1 <= mx) {
                        Md *d = &o->f8[nm - 1];
                        UvAnimData_LoadFile(&d->f240, file);
                        Model_SetUvAnim(&d->f10, &d->f240);
                        n1++;
                    }
                } else if (!strcmp(ext, D_08A2011C) && strstr(name, D_08A20108)) {
                    if (n3 <= mx) {
                        Md *d = &o->f8[nm - 1];
                        MaterialAnim_LoadFile(&d->f274, file);
                        Model_SetMaterialAnim(&d->f10, &d->f274);
                        n3++;
                    }
                } else if (!strcmp(ext, D_08A20124) && strstr(name, D_08A20108)) {
                    if (n4 <= mx) {
                        Md *d = &o->f8[nm - 1];
                        ColorAnim_Load(&d->f264, file);
                        Model_SetColorAnim(&d->f10, &d->f264);
                        n4++;
                    }
                } else if (!strcmp(ext, D_08A2012C)) {
                    if (strstr(name, D_08A20130)) {
                        char list[0x100];
                        memset(list, 0, 0xFF);
                        sprintf(list, D_08A2013C, id);
                        Treasure_Load(list);
                    } else if (strstr(name, D_08A20154)) {
                        o->fA0 = 0;
                        o->fA0 = File_Load(file, 0, 0, -1, 0, 0);
                    }
                } else if (!strcmp(ext, D_08A20160) || !strcmp(ext, D_08A20164)) {
                    for (i = 0; i < 0xF1; i++) {
                        if (!strcmp(g_SoundBankFiles[i], name)) {
                            Sound_LoadBank(g_Sound, i);
                            o->f168.push_back(i);
                        }
                    }
                } else if (!strcmp(ext, D_08A1FE54)) {
                    if (strstr(name, D_08A1FE24)) {
                        int load = 1;
                        int tex = BustTex_FindIdByPath(name);
                        if (tex == 0x50 || tex == 0x51 || tex == 0x52 || tex == 0x58) {
                            int idx = BustTex_FindVariantByPath(name);
                            int var = -1;
                            switch (tex) {
                            case 0x50: var = Var_Get(0xE); break;
                            case 0x51: var = Var_Get(0xF); break;
                            case 0x52: var = Var_Get(0x10); break;
                            case 0x58: var = Var_Get(0x11); break;
                            }
                            if (idx != var) load = 0;
                        }
                        if (tex >= 0 && load) TexBank_Load(name, tex, 0);
                    } else if (strstr(name, D_08A1FE34)) {
                        int tex = DungeonIcon_FindIdByPath(name);
                        if (tex >= 0) TexBank_Load(name, tex, 0);
                    }
                }
            } else if (strstr(name, D_08A20168) && strstr(name, D_08A20170)) {
                for (int j = 0; j < 0xF1; j++) {
                    if (!strcmp(g_SoundBankFiles[j], name) && j >= 0) {
                        Sound_LoadBank(g_Sound, j);
                        o->f168.push_back(j);
                        break;
                    }
                }
            }
        }
    }
    BgField_ApplyParam(o, id);
    if ((o->f4 & 1) && o->fC) BgField_LoadParts(o, base, id);
    for (i = 0; i < 5; i++) {
        switch (id) {
        case 0x3B:
            if (i == 3 || i == 4) o->f144.push_back(&o->f8[i]);
            else o->f138.push_back(&o->f8[i]);
            break;
        case 0x3C:
            if (i == 1) o->f144.push_back(&o->f8[i]);
            else o->f138.push_back(&o->f8[i]);
            break;
        default:
            o->f138.push_back(&o->f8[i]);
            break;
        }
    }
    o->fF4 = o->f19C = 0xFF9B9B9B;
    o->f100 = o->fFC = 1.0f;
    o->fF8 = 0;
    FieldDirectory_Dtor(&dir, 2);
}
}
