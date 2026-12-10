typedef struct SaveDlg { int f0; int mode; unsigned char active; unsigned char done; char pad[2]; char params[1]; } SaveDlg;
void SaveData_InitExtraParams(SaveDlg *d, void *params, int mode);
void SaveData_InitParams(SaveDlg *d, void *params);
void func_089155BC(SaveDlg *d, void *params);
void func_089156FC(SaveDlg *d, void *params);
void func_08915708(SaveDlg *d, void *params);
int sceUtilitySavedataInitStart(void *params);
void func_08915750(SaveDlg *d);
int SaveDialog_Start(SaveDlg *d, int mode)
{
    d->mode = mode;
    if (d->active)
        return 0;
    if (d->mode == -1 || d->mode == 4)
        return 0;
    if (mode == 3)
        SaveData_InitExtraParams(d, d->params, mode);
    else
        SaveData_InitParams(d, d->params);
    switch (mode) {
    case 0:
        func_089155BC(d, d->params);
        break;
    case 1:
        func_089156FC(d, d->params);
        break;
    case 2:
        func_08915708(d, d->params);
        break;
    case 3:
        func_089156FC(d, d->params);
        break;
    default:
        return 0;
    }
    if (sceUtilitySavedataInitStart(d->params) != 0) {
        func_08915750(d);
        return 0;
    }
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
