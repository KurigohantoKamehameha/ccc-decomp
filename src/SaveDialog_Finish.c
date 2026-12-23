struct D { int f0; int mode; unsigned char active; unsigned char done; };
int sceUtilitySavedataGetStatus(void); int sceUtilitySavedataShutdownStart(void); void SaveDialog_FreeIcons(struct D *d);
void SaveDialog_Finish(struct D *d){ if (!d->active) return; if (d->mode == -1 || d->mode == 4) return; switch (sceUtilitySavedataGetStatus()) { case 1: break; case 2: d->done = 1; break; case 3: d->done = 0; sceUtilitySavedataShutdownStart(); break; case 4: break; case 0: d->mode = -1; d->active = 0; SaveDialog_FreeIcons(d); break; } }
