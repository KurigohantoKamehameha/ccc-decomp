typedef struct SaveDlg { int f0; int mode; unsigned char active; unsigned char done; char pad[2]; char params[1]; } SaveDlg;
void SaveData_InitExtraParams(SaveDlg *d, void *params, int mode);
void SaveData_InitParams(SaveDlg *d, void *params);
void SaveDialog_SetupSave(SaveDlg *d, void *params);
void SaveDialog_SetupMode4(SaveDlg *d, void *params);
void SaveDialog_SetupMode7(SaveDlg *d, void *params);
int sceUtilitySavedataInitStart(void *params);
void SaveDialog_FreeIcons(SaveDlg *d);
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
        SaveDialog_SetupSave(d, d->params);
        break;
    case 1:
        SaveDialog_SetupMode4(d, d->params);
        break;
    case 2:
        SaveDialog_SetupMode7(d, d->params);
        break;
    case 3:
        SaveDialog_SetupMode4(d, d->params);
        break;
    default:
        return 0;
    }
    if (sceUtilitySavedataInitStart(d->params) != 0) {
        SaveDialog_FreeIcons(d);
        return 0;
    }
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
