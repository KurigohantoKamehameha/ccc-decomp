typedef struct Sub { char p[8]; unsigned char on; } Sub;
typedef struct O { char p[0x124]; Sub s; } O;
extern void func_089A44AC(void *, O *);
extern void func_088BA8B8(void *);
extern void func_08874300(void *);
extern void func_088B8F00(void *);
extern void func_0888CE88(void *);
extern void func_088C9E4C(void);
void func_088C9E78(O *o)
{
    Sub *s;
    func_089A44AC((char *)o + 0x110, o);
    func_088BA8B8((char *)o + 0x2C0);
    func_08874300((char *)o + 0x190);
    func_088B8F00((char *)o + 0x50);
    func_088B8F00((char *)o + 0xB0);
    func_0888CE88((char *)o + 0x130);
    s = &o->s;
    if (s->on == 1) func_088C9E4C();
}
