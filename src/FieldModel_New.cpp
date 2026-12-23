extern "C" { void *Mem_New(unsigned); void *UvAnimData_Ctor(void *); void *func_088FAA7C(void *); void *Motion_Ctor(void *); void *MaterialAnim_Ctor(void *); void *func_088E3B70(void *); void *__vec_new(int, int, int, void (*)(void)); void FieldModelInstance_Ctor(void); }
struct T1 { int w[9]; T1() { UvAnimData_Ctor(this); } };
struct T2 { int w[2]; T2() { func_088FAA7C(this); } };
struct T3 { int w[2]; T3() { Motion_Ctor(this); } };
struct T4 { int w[6]; T4() { MaterialAnim_Ctor(this); } };
struct T5 { int w[264]; T5() { func_088E3B70(this); } };
struct Mdl { char p[560]; unsigned char f230; char q[15]; };
struct Obj { Mdl *f0; char p[32]; T1 f24; T2 f48; T3 f50; T4 f58; T5 f70; int f490, f494, f498, f49C; static void *operator new(unsigned n) { return Mem_New(n); } };
extern "C" { extern const char D_089BDBA0[], D_089BDBAC[], D_089BDBB4[], D_089BDBBC[], D_089BDBC4[]; void func_088FB358(Mdl *, char *, unsigned, unsigned char); void func_088FCFEC(Mdl *, float); void Model_ShowShape(Mdl *, const char *, int); void func_088FD4DC(Mdl *, Mdl *, unsigned, unsigned char); void Path_StripExt(char *, char *); int sprintf(char *, const char *, ...); void UvAnimData_LoadFile(void *, char *); void func_088FB5A0(Mdl *, void *); void MaterialAnim_LoadFile(void *, char *); void func_088FB5B0(Mdl *, void *); void Motion_LoadFile(void *, char *); void func_088FB4EC(Mdl *, void *); void func_088FB654(float, Mdl *, int, int, int, char); void func_088FAB18(void *, char *); void func_088FB5A8(Mdl *, void *); }
extern "C" Obj *FieldModel_New(char *name, int n, short flags, unsigned fl, float f)
{
    Obj *o = new Obj;
    o->f0 = (Mdl *)__vec_new(0, n, 0x240, FieldModelInstance_Ctor);
    o->f58.w[3] = 0;
    if (flags & 0x10) fl |= 0x10;
    if (flags & 0x20) fl |= 8;
    func_088FB358(o->f0, name, fl | 2, 0);
    func_088FCFEC(o->f0, f);
    o->f0->f230 = 0;
    Model_ShowShape(o->f0, D_089BDBA0, 0);
    for (int i = 1; i < n; i++) {
        func_088FD4DC(&o->f0[i], o->f0, 0, 0);
        func_088FCFEC(&o->f0[i], f);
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
            for (int i = 0; i < n; i++) func_088FB5A0(&o->f0[i], &o->f24);
        }
        if (flags & 2) {
            sprintf(path, D_089BDBB4, base);
            MaterialAnim_LoadFile(&o->f58, path);
            for (int i = 0; i < n; i++) func_088FB5B0(&o->f0[i], &o->f58);
        }
        if (flags & 4) {
            sprintf(path, D_089BDBBC, base);
            Motion_LoadFile(&o->f50, path);
            o->f50.w[1] = 0;
            for (int i = 0; i < n; i++) {
                func_088FB4EC(&o->f0[i], &o->f50);
                func_088FB654(0.0f, &o->f0[i], 0, 0, 1, 0);
            }
        }
        if (flags & 8) {
            sprintf(path, D_089BDBC4, base);
            func_088FAB18(&o->f48, path);
            for (int i = 0; i < n; i++) func_088FB5A8(&o->f0[i], &o->f48);
        }
    }
    return o;
}
