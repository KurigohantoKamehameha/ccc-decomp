#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry { char pad00[0x29]; unsigned char f29; } Entry;
extern void *D_08A29B10;
Entry *Binder_Get(void);
int SystemDialog_IsBusy(void *);
void *func_088E11BC(void);
int func_088E12E4(void *);
extern "C++" {
struct Obj1 { int a; }; struct Obj2 { int a; };
inline Obj1 *Mgr() { return (Obj1 *)D_08A29B10; }
inline Obj2 *Cur() { return (Obj2 *)func_088E11BC(); }
}
int Dialog_GetError(void) {
    int p; if (Binder_Get()->f29 == 0) { p = (int)Mgr(); if (!p) return 0; p = SystemDialog_IsBusy((void *)p); } else { p = (int)Cur(); if (!p) return 0; p = func_088E12E4((void *)p); } return p;
}
}
