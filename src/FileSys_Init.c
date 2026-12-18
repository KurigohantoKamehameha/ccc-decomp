typedef struct FsConfig { int f0, f4, f8, fC, f10, f14, f18, f1C, f20; } FsConfig;
extern char D_089BE6B0[1], D_089BE6B8[1];
extern void *D_08B6C450;
extern int D_08B6C454, D_08B6C458;
int sceUmdCheckMedium(void);
int sceUmdWaitDriveStatCB(int, int);
int sceUmdActivate(int, const char *);
int scePowerRegisterCallback(int, int);
void func_0890D6E0(void);
void func_089848B0(void *);
void *memset(void *, int, unsigned int);
int func_0896DDD4(FsConfig *, int *);
int func_0896DF80(FsConfig *, void *, int);
void *Heap_Get(int);
void *Heap_New(void *, unsigned int, int, int, const char *, int);
int func_08979D34(void);
void Binder_Init(void);
void func_0890B758(int);
void func_0890B31C(void);
int func_0897AA14(int *);
void FileSys_Init(void)
{
    FsConfig cfg;
    int size;
    if (sceUmdCheckMedium() == 0)
        sceUmdWaitDriveStatCB(2, 0);
    sceUmdActivate(1, D_089BE6B0);
    sceUmdWaitDriveStatCB(0x20, 0);
    func_089848B0(func_0890D6E0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.f0 = 0;
    cfg.f4 = 2;
    cfg.f8 = 4;
    cfg.fC = 2;
    cfg.f10 = 4;
    cfg.f18 = 2;
    cfg.f1C = 4;
    cfg.f20 = 0x80;
    func_0896DDD4(&cfg, &size);
    D_08B6C450 = Heap_New(Heap_Get(3), size, 3, 0x10, D_089BE6B8, 0x6C);
    func_0896DF80(&cfg, D_08B6C450, size);
    D_08B6C458 = scePowerRegisterCallback(-1, func_08979D34());
    Binder_Init();
    func_0890B758(1);
    func_0890B31C();
    func_0890B758(0);
    func_0897AA14(&D_08B6C454);
}
