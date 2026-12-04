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
extern void *D_08A29B10;
int func_08914714(void *);
void func_08914220(Obj *, MsgParam);
void func_08914148(Obj *obj, MsgParam p) {
    if (obj->f314 == 0 && obj->f48 == 0 && func_08914714(D_08A29B10) == 0) {
        func_08914220(obj, p);
    }
}

}
