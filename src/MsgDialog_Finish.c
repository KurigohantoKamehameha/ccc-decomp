struct D { unsigned char f0, f1; };
int sceUtilityMsgDialogGetStatus(void); int sceUtilityMsgDialogShutdownStart(void);
void MsgDialog_Finish(struct D *d){ if (!d->f0) return; switch (sceUtilityMsgDialogGetStatus()) { case 1: break; case 2: d->f1 = 1; break; case 3: d->f1 = 0; sceUtilityMsgDialogShutdownStart(); break; case 4: break; case 0: d->f0 = 0; break; } }
