typedef struct { char pad[0x48]; int index; char gap[8]; void *assets; } Tutorial;
typedef struct { char pad[12]; void *data; } Bank;
extern int Pak_PendingCount(void);
extern const char *g_TutorialNames[1];
extern const char s_interface_tutorial_tutorial_s_txb[1];
extern int sprintf(char *, const char *, ...);
extern void TexBank_Load(char *, int, void *);
extern Bank *TexBank_Get(int);
extern void *PackFile_GetCount(void *);
extern void LoadScreen_SetMode(void *);
int Tutorial_LoadAssets(Tutorial *self)
{
    char path[256];
    if (Pak_PendingCount() == 0) {
        sprintf(path, s_interface_tutorial_tutorial_s_txb, g_TutorialNames[self->index]);
        TexBank_Load(path, 0x13A, 0);
        self->assets = PackFile_GetCount(TexBank_Get(0x13A)->data);
        LoadScreen_SetMode(0);
        return 1;
    }
    return 0;
}
