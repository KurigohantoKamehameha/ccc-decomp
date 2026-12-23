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
int SystemDialog_IsBusy(void *);
void MsgDialogTask_Start(Obj *, MsgParam);
void MsgDialogTask_Request(Obj *obj, MsgParam p) {
    if (obj->f314 == 0 && obj->f48 == 0 && SystemDialog_IsBusy(D_08A29B10) == 0) {
        MsgDialogTask_Start(obj, p);
    }
}

}
