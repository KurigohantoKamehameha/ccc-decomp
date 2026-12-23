extern "C" { void *Mem_New(unsigned); void *UvAnimData_Ctor(void *); void *ColorAnim_Ctor(void *); void *Motion_Ctor(void *); void *MaterialAnim_Ctor(void *); void *PaletteAnim_Ctor(void *); void *__vec_new(int, int, int, void (*)(void)); void FieldModelInstance_Ctor(void); }
struct T1 { int w[9]; T1() { UvAnimData_Ctor(this); } };
struct T2 { int w[2]; T2() { ColorAnim_Ctor(this); } };
struct T3 { int w[2]; T3() { Motion_Ctor(this); } };
struct T4 { int w[6]; T4() { MaterialAnim_Ctor(this); } };
struct T5 { int w[264]; T5() { PaletteAnim_Ctor(this); } };
struct Mdl { char p[560]; unsigned char f230; char q[15]; };
struct Obj { Mdl *f0; char p[32]; T1 f24; T2 f48; T3 f50; T4 f58; T5 f70; int f490, f494, f498, f49C; static void *operator new(unsigned n) { return Mem_New(n); } };
extern "C" { extern const char D_089BDBA0[], D_089BDBAC[], D_089BDBB4[], D_089BDBBC[], D_089BDBC4[]; void Model_Load(Mdl *, char *, unsigned, unsigned char); void Model_SetScale(Mdl *, float); void Model_ShowShape(Mdl *, const char *, int); void Model_InitFrom(Mdl *, Mdl *, unsigned, unsigned char); void Path_StripExt(char *, char *); int sprintf(char *, const char *, ...); void UvAnimData_LoadFile(void *, char *); void Model_SetUvAnim(Mdl *, void *); void MaterialAnim_LoadFile(void *, char *); void Model_SetMaterialAnim(Mdl *, void *); void Motion_LoadFile(void *, char *); void Model_AddMotion(Mdl *, void *); void Model_PlayMotion(float, Mdl *, int, int, int, char); void ColorAnim_Load(void *, char *); void Model_SetColorAnim(Mdl *, void *); }
extern "C" Obj *FieldModel_New(char *name, int n, short flags, unsigned fl, float f)
{
    Obj *o = new Obj;
    o->f0 = (Mdl *)__vec_new(0, n, 0x240, FieldModelInstance_Ctor);
    o->f58.w[3] = 0;
    if (flags & 0x10) fl |= 0x10;
    if (flags & 0x20) fl |= 8;
    Model_Load(o->f0, name, fl | 2, 0);
    Model_SetScale(o->f0, f);
    o->f0->f230 = 0;
    Model_ShowShape(o->f0, D_089BDBA0, 0);
    for (int i = 1; i < n; i++) {
        Model_InitFrom(&o->f0[i], o->f0, 0, 0);
        Model_SetScale(&o->f0[i], f);
        o->f0[i].f230 = 0;
        Model_ShowShape(&o->f0[i], D_089BDBA0, 0);
    }
    o->f490 = -1;
    o->f498 = 0;
    o->f494 = n;
    if (flags) {
        char base[32];
        char path[32];
        Path_StripExt(name, base);
        if (flags & 1) {
            sprintf(path, D_089BDBAC, base);
            UvAnimData_LoadFile(&o->f24, path);
            for (int i = 0; i < n; i++) Model_SetUvAnim(&o->f0[i], &o->f24);
        }
        if (flags & 2) {
            sprintf(path, D_089BDBB4, base);
            MaterialAnim_LoadFile(&o->f58, path);
            for (int i = 0; i < n; i++) Model_SetMaterialAnim(&o->f0[i], &o->f58);
        }
        if (flags & 4) {
            sprintf(path, D_089BDBBC, base);
            Motion_LoadFile(&o->f50, path);
            o->f50.w[1] = 0;
            for (int i = 0; i < n; i++) {
                Model_AddMotion(&o->f0[i], &o->f50);
                Model_PlayMotion(0.0f, &o->f0[i], 0, 0, 1, 0);
            }
        }
        if (flags & 8) {
            sprintf(path, D_089BDBC4, base);
            ColorAnim_Load(&o->f48, path);
            for (int i = 0; i < n; i++) Model_SetColorAnim(&o->f0[i], &o->f48);
        }
    }
    return o;
}
