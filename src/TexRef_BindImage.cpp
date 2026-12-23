#ifdef __cplusplus
extern "C" {
#endif
struct TexInfo {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    short fA;
    int fC;
    void *f10;
    unsigned int flags;
};
struct TexHolder { int f0, f4; struct TexInfo *info; };
struct Obj { unsigned int flags; char pad[0x10]; struct TexHolder *holder; };
extern int D_08A29758;
void func_08997110(int, int, int, int);
void func_0899728C(int, int, int, int, void *);
int sceGeEdramGetAddr(void);
void *PrimFilter_GetBuffer(void);
void TexRef_BindImage(struct Obj *o) {
    if (o->flags & 4) {
        if (!(o->holder->info->flags & 1)) {
            func_08997110(o->holder->info->f0, 0, 0, o->holder->info->f2);
            func_0899728C(0, o->holder->info->f4, o->holder->info->f6, o->holder->info->f8, o->holder->info->f10);
        }
    } else if (o->flags & 2) {
        int vram = sceGeEdramGetAddr();
        int off = ((D_08A29758 % 2) ^ 1) * 0x44000; int ptr = vram + off;
        func_08997110(1, 0, 0, 0);
        func_0899728C(0, 0x200, 0x200, 0x200, (void *)ptr);
    } else if (o->flags & 0x20) {
        func_08997110(1, 0, 0, 0);
        func_0899728C(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}
#ifdef __cplusplus
}
#endif
