struct A { char p[0x8DC]; int f8DC; };
struct Battle { A *f0; char p[0x14]; int f18; char q[0x12D4]; void *f12F0; char r[0xC]; char lay[0x60]; bool f1360; int Id() const { return f18; } };
extern "C" int func_0880BBC8(struct A *);
extern "C" {
extern const char D_089B09C8[1], D_089B09D8[1], D_089B09EC[1], D_089B0A08[1], D_089B0A28[1], D_089B0A48[1];
int func_088160E0(bool);
int Pak_PendingCount(void);
void func_0883CC98(void);
int func_0880BBC8(struct A *);
int Chara_GetSlot(int);
int sprintf(char *, const char *, ...);
int MotionPak_Load(const char *, int);
void MotionSet_SetPak(int, int, int);
void *ObjFile_FindDataByName(const char *, int, int);
void EffectSystem_AddPack(void *, int, int);
void LayoutRes_Load(const char *, int, bool);
void ResTable_Add(const char *, int);
void TexBank_Load(const char *, int, int);
void Layout_Setup(void *, int, int, int, bool, bool);
int func_0883FF2C(int);
void func_08849554(Battle *, int, int);
int func_08840AE0(Battle *b)
{
    char buf[0x100];
    if (b->f1360)
        return func_088160E0(1) != 1;
    if (!Pak_PendingCount()) {
        func_0883CC98();
        int n = -1;
        if (b->f0)
            n = func_0880BBC8(b->f0);
        int id = b->Id();
        if (b->f18 == 0x2D) {
            id = 0x13;
            n = 1;
        } else if (b->f18 == 0x21) {
            id = 0x12;
            n = 1;
        }
        if (n < 0)
            sprintf(buf, D_089B09C8, Chara_GetSlot(id));
        else
            sprintf(buf, D_089B09D8, Chara_GetSlot(id), n);
        int h = MotionPak_Load(buf, 0);
        MotionSet_SetPak(b->f0->f8DC, 3, h);
        sprintf(buf, D_089B09EC, Chara_GetSlot(id));
        void *p = b->f12F0 = ObjFile_FindDataByName(buf, 0, 0);
        if (p)
            EffectSystem_AddPack(p, 0, 0);
        if (b->f18 == 0x12 || b->f18 == 0x21) {
            sprintf(buf, D_089B0A08, Chara_GetSlot(id));
            LayoutRes_Load(buf, 0x7D9, 1);
            sprintf(buf, D_089B0A28, Chara_GetSlot(id));
            ResTable_Add(buf, 0x7D1);
            sprintf(buf, D_089B0A48, Chara_GetSlot(id));
            TexBank_Load(buf, 0x1F7, 0);
            Layout_Setup(b->lay, 0x7D9, 0x7D1, 0x1F7, 1, 1);
        }
        int k = func_0883FF2C(b->f18);
        if (k == -1)
            return 1;
        func_08849554(b, k, 0);
        b->f1360 = 1;
    }
    return 0;
}
}
