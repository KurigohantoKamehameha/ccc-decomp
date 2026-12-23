typedef struct Params { int w[0x29C / 4]; } Params;
typedef struct Dlg { unsigned char active; char pad1[3]; char params[0x244 - 4]; int f244; } Dlg;
void MsgDialog_SetupParams(Dlg *d, void *params, Params p);
int sceUtilityMsgDialogInitStart(void *params);
int MsgDialog_Start(Dlg *d, Params p)
{
    d->f244 = 0;
    if (d->active)
        return 0;
    MsgDialog_SetupParams(d, d->params, p);
    if (sceUtilityMsgDialogInitStart(d->params) != 0)
        return 0;
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
