extern "C" {

void Save_ApplyLoaded(void);
int memcpy(void *, int *, int *);
extern unsigned char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Load(void)
{
    int *new_var;
    new_var = &g_Checkpoint;
    memcpy((&g_Save) + 0x5C, &g_Checkpoint, &D_339D8);
    Save_ApplyLoaded();
}
}
