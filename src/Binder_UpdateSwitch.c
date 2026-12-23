struct Inst {
    char pad0[0xC];
    void *fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    unsigned char f20;
    char pad1[7];
    unsigned char f28;
};
struct Inst *Binder_Get(void);
int Binder_Unbind(void);
int Install_OpenDiscDns(void);
int Install_OpenSavedDns(void);
void func_08970EB4(void *, int);
void func_08970BF0(void *);
void func_089717E4(void *, int *);
void func_08973B44(void *, int *);
void Binder_UpdateSwitch(void) {
    struct Inst *s = Binder_Get();
    if (!s->f18) return;
    switch (s->f1C) {
    case 0:
        break;
    case 1:
        if (Binder_Unbind() == 0) {
            int r;
            if (s->f18 != 2) r = Install_OpenDiscDns();
            else r = Install_OpenSavedDns();
            if (r == 0) {
                s->f28 = 0;
                s->f1C = 3;
            }
        }
        break;
    case 2:
        if (s->f18 != 2) func_08970EB4(s->fC, 2);
        else func_08970BF0(s->fC);
        s->f28 = 0;
        s->f1C = 3;
        break;
    case 3:
        if (s->f14 == 0) {
            int st;
            func_089717E4(s->fC, &st);
            if (st == 2) {
                if (s->f18 == 1) {
                    s->f14 = 1;
                } else if (s->f18 == 2) {
                    int tmp;
                    func_08973B44(s->fC, &tmp);
                    s->f14 = 2;
                    s->f1C = 0;
                }
                s->f18 = 0;
                s->f20 = 1;
            } else if (st == 6) {
                s->f1C = !s->f20 ? 1 : 2;
            }
        }
        break;
    }
}
