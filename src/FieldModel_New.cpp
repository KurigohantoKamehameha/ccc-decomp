extern "C" {
void *Mem_New(unsigned);
void *UvAnimData_Ctor(void *);
void *ColorAnim_Ctor(void *);
void *Motion_Ctor(void *);
void *MaterialAnim_Ctor(void *);
void *PaletteAnim_Ctor(void *);
void *__vec_new(int, int, int, void (*)(void));
void FieldModelInstance_Ctor(void);
}

struct T1 {
    int w[9];

    T1() { UvAnimData_Ctor(this); }
};

struct T2 {
    int w[2];

    T2() { ColorAnim_Ctor(this); }
};

struct T3 {
    int w[2];

    T3() { Motion_Ctor(this); }
};

struct T4 {
    int w[6];

    T4() { MaterialAnim_Ctor(this); }
};

struct T5 {
    int w[264];

    T5() { PaletteAnim_Ctor(this); }
};

struct Mdl {
    char p[560];
    unsigned char used;
    char q[15];
};

struct Obj {
    Mdl *models;
    char p[32];
    T1 uvAnim;
    T2 colorAnim;
    T3 motion;
    T4 materialAnim;
    T5 paletteAnim;
    int category, modelCount, flags, pad49C;

    static void *operator new(unsigned n) { return Mem_New(n); }
};

extern "C" {
extern const char D_089BDBA0[], D_089BDBAC[], D_089BDBB4[], D_089BDBBC[], D_089BDBC4[];
void Model_Load(Mdl *, char *, unsigned, unsigned char);
void Model_SetScale(Mdl *, float);
void Model_ShowMesh(Mdl *, const char *, int);
void Model_InitFrom(Mdl *, Mdl *, unsigned, unsigned char);
void Path_StripExt(char *, char *);
int sprintf(char *, const char *, ...);
void UvAnimData_LoadFile(void *, char *);
void Model_SetUvAnim(Mdl *, void *);
void MaterialAnim_LoadFile(void *, char *);
void Model_SetMaterialAnim(Mdl *, void *);
void Motion_LoadFile(void *, char *);
void Model_AddMotion(Mdl *, void *);
void Model_PlayMotion(float, Mdl *, int, int, int, char);
void ColorAnim_Load(void *, char *);
void Model_SetColorAnim(Mdl *, void *);
}

extern "C" Obj *FieldModel_New(char *name, int n, short flags, unsigned int fl, float f)
{
    Obj *o = new Obj;
    o->models = (Mdl *)__vec_new(0, n, 0x240, FieldModelInstance_Ctor);
    o->materialAnim.w[3] = 0;
    if (flags & 0x10)
        fl |= 0x10;
    if (flags & 0x20)
        fl |= 8;
    Model_Load(o->models, name, fl | 2, 0);
    Model_SetScale(o->models, f);
    o->models->used = 0;
    Model_ShowMesh(o->models, D_089BDBA0, 0);
    for (int i = 1; i < n; i++) {
        Model_InitFrom(&o->models[i], o->models, 0, 0);
        Model_SetScale(&o->models[i], f);
        o->models[i].used = 0;
        Model_ShowMesh(&o->models[i], D_089BDBA0, 0);
    }
    o->category = -1;
    o->flags = 0;
    o->modelCount = n;
    if (flags) {
        char base[32];
        char path[32];
        Path_StripExt(name, base);
        if (flags & 1) {
            sprintf(path, D_089BDBAC, base);
            UvAnimData_LoadFile(&o->uvAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetUvAnim(&o->models[i], &o->uvAnim);
        }
        if (flags & 2) {
            sprintf(path, D_089BDBB4, base);
            MaterialAnim_LoadFile(&o->materialAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetMaterialAnim(&o->models[i], &o->materialAnim);
        }
        if (flags & 4) {
            sprintf(path, D_089BDBBC, base);
            Motion_LoadFile(&o->motion, path);
            o->motion.w[1] = 0;
            for (int i = 0; i < n; i++) {
                Model_AddMotion(&o->models[i], &o->motion);
                Model_PlayMotion(0.0f, &o->models[i], 0, 0, 1, 0);
            }
        }
        if (flags & 8) {
            sprintf(path, D_089BDBC4, base);
            ColorAnim_Load(&o->colorAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetColorAnim(&o->models[i], &o->colorAnim);
        }
    }
    return o;
}
