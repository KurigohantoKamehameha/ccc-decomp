extern "C" {

typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;
typedef struct Obj {
    char pad0[0x48];
    unsigned char f48;
    char pad49[0x314 - 0x49];
    unsigned char f314;
} Obj;
extern char g_Pad[];
int MsgDialog_Start(void *, MsgParam);
void func_0890E8CC(void *, unsigned char, unsigned char);
void func_08914220(Obj *obj, MsgParam p) {
    if (MsgDialog_Start(&obj->f48, p) != 0) {
        int z1 = 0;
        int z2 = 0;
        obj->f314 = 1;
        func_0890E8CC(&g_Pad, z1, z2);
    }
}

}
