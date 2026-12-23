#ifdef __cplusplus
extern "C" {
#endif
typedef struct TexInfo { unsigned short f0, f2, f4, f6, f8, fA; int fC; int f10; int flags; } TexInfo;
typedef struct Tex { int f0, f4; TexInfo *info; } Tex;
typedef struct Obj { int flags; char pad[0x10]; Tex *tex; } Obj;
typedef struct CmdBuf { unsigned int *cur; } CmdBuf;
extern CmdBuf *D_08B64DE0;
static inline void Cmd16(int a, int b, int c, int d) { unsigned int *p = D_08B64DE0->cur; p[0] = 0x16; p[1] = a; p[2] = b; p[3] = c; p[4] = d; D_08B64DE0->cur += 5; *D_08B64DE0->cur = 0; }
static inline void Cmd17(int a, int b, int c, int d, int e) { unsigned int *p = D_08B64DE0->cur; p[0] = 0x17; p[1] = a; p[2] = b; p[3] = c; p[4] = d; p[5] = e; D_08B64DE0->cur += 6; *D_08B64DE0->cur = 0; }
static inline void Cmd6(int a, int b) { unsigned int *p = D_08B64DE0->cur; p[0] = 6; p[1] = a; p[2] = b; D_08B64DE0->cur += 3; *D_08B64DE0->cur = 0; }
void TexRef_QueueImage(Obj *o) {
    if ((o->flags & 4) && !(o->tex->info->flags & 1)) {
        Cmd16(o->tex->info->f0, 0, 0, o->tex->info->f2);
        Cmd17(0, o->tex->info->f4, o->tex->info->f6, o->tex->info->f8, o->tex->info->f10);
        if ((unsigned)o->tex->info->f0 == 4 || (unsigned)o->tex->info->f0 == 5 || (unsigned)o->tex->info->f0 == 6 || (unsigned)o->tex->info->f0 == 7) Cmd6(0, 1);
        else Cmd6(0, 1);
    }
}
#ifdef __cplusplus
}
#endif
