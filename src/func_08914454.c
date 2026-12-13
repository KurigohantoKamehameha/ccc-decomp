typedef struct Menu { char pad0[0x50]; unsigned char busy; char pad1[0x68C - 0x51]; int mode; unsigned char locked; } Menu;
extern void *D_08A29B10;
int func_08914714(void *);
void func_08914524(Menu *, int);
void func_08914454(Menu *m, int mode)
{
    if (!m->locked && !m->busy && !func_08914714(D_08A29B10)) {
        int ok;
        switch (mode) {
        case 0: case 1: case 2: case 3: ok = 1; break;
        default: ok = 0; break;
        }
        if (ok) {
            func_08914524(m, mode);
            m->mode = mode;
        }
    }
}
