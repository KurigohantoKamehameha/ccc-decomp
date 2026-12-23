typedef struct Menu { char pad0[0x50]; unsigned char busy; char pad1[0x68C - 0x51]; int mode; unsigned char locked; } Menu;
extern void *D_08A29B10;
int SystemDialog_IsBusy(void *);
void SaveDialogTask_Start(Menu *, int);
void SaveDialogTask_Request(Menu *m, int mode)
{
    if (!m->locked && !m->busy && !SystemDialog_IsBusy(D_08A29B10)) {
        int ok;
        switch (mode) {
        case 0: case 1: case 2: case 3: ok = 1; break;
        default: ok = 0; break;
        }
        if (ok) {
            SaveDialogTask_Start(m, mode);
            m->mode = mode;
        }
    }
}
