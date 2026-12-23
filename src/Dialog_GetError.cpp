#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry { char pad00[0x29]; unsigned char f29; } Entry;
extern void *g_SystemDialog;
Entry *Binder_Get(void);
int SystemDialog_IsBusy(void *);
void *InstallNotice_Get(void);
int InstallNotice_IsOpen(void *);
extern "C++" {
struct Obj1 { int a; }; struct Obj2 { int a; };
inline Obj1 *Mgr() { return (Obj1 *)g_SystemDialog; }
inline Obj2 *Cur() { return (Obj2 *)InstallNotice_Get(); }
}
int Dialog_GetError(void) {
    int p; if (Binder_Get()->f29 == 0) { p = (int)Mgr(); if (!p) return 0; p = SystemDialog_IsBusy((void *)p); } else { p = (int)Cur(); if (!p) return 0; p = InstallNotice_IsOpen((void *)p); } return p;
}
}
