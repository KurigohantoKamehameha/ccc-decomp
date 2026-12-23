#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags { unsigned int b0 : 1, b1 : 3, b4 : 1, rest : 27; } Flags;
extern char *D_08A27470;
extern Flags D_08AF0CE0;
char *func_08953A60(char *, int);
char *func_08955624(char *, int);
char *func_089438F8(char *, int);
char *func_0894D6F0(char *, int);
int func_089469D4(void);
int func_08943AEC(void);
void func_08947948(char *, int);
int func_08947B3C(void);
int func_0894E1C8(void);
char *func_08956374(void) {
    unsigned int limit = 0x80000;
    char *base = D_08A27470;
    char *p = func_08953A60(base, 0x20);
    p = func_08955624(p, 0x80);
    p = func_089438F8(p, 0x80);
    p = func_0894D6F0(p, 0x100);
    unsigned int used = p - base;
    char *end = p;
    unsigned int size = limit;
    if (used > limit) return 0;
    func_089469D4();
    func_08943AEC();
    D_08AF0CE0.b0 = 1;
    D_08AF0CE0.b4 = 1;
    func_08947948(end, size - used);
    func_08947B3C();
    func_0894E1C8();
    return end;
}
#ifdef __cplusplus
}
#endif
