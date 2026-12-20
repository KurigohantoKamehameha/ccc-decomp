typedef struct { char pad[0x1A0]; } State;
extern const char D_089BBA68[1];
extern State *D_08A293E8;
extern int LayoutRes_Load(const char *, int, int);
extern void *LayoutRes_Get(int, int);
extern void func_088E4E24(void *, float *);
extern void func_088E4AE0(void *, int);
extern void func_088E4C00(void *, int);
extern void *Mem_New(unsigned int);
extern void func_088BDC60(State *);
extern void func_088BDD2C(State *);
void DungeonMenu_Open(void)
{
    float pos[4];
    State *result;
    State *s;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0;
    LayoutRes_Load(D_089BBA68, 0x31, 1);
    func_088E4E24(LayoutRes_Get(0x31, 1), pos);
    func_088E4AE0(LayoutRes_Get(0x31, 1), 25);
    func_088E4C00(LayoutRes_Get(0x31, 1), 5);
    result = 0;
    s = Mem_New(sizeof(State));
    if (s) {
        func_088BDC60(s);
        result = s;
    }
    D_08A293E8 = result;
    func_088BDD2C(result);
}
