extern "C" {

typedef struct EventMgr {
    int f0;
    char pad4[0xDC - 4];
    unsigned char fDC;
    char padDD[0x1C0 - 0xDD];
    void *f1C0;
} EventMgr;
void func_088D6908(void *, void *);
void func_088180B8(void);
void func_088DAA68(void *, int, int);
void Event_ReleasePakById(void *, int);
void Event_RequestPak(void *, void *, int, int, int);
void Event_LoadPak(EventMgr *e, void *arg) {
    if (e->fDC != 0) {
        func_088D6908(e->f1C0, arg);
        e->fDC = 0;
    } else {
        func_088180B8();
        func_088DAA68(e->f1C0, 0, 0);
        Event_ReleasePakById(e->f1C0, 0);
        Event_RequestPak(e->f1C0, arg, 0, 0, 0);
    }
    e->f0 = 1;
}

}
