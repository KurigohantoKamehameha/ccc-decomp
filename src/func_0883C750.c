typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Mat { float m[4][4]; } Mat;

extern void func_0883C604(void *);
extern void __vec_new(void *, int, int, void (*)(void *));
void *func_0883C750(char *p)
{
    func_0883C604(p);
    func_0883C604(p + 0x80);
    __vec_new(p + 0x100, 4, 0x80, func_0883C604);
    return p;
}
