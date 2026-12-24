extern "C" {

int Save_SetResumePoint(int, int, int);
int memcpy(int *, void *, int *);
extern unsigned char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Create(int arg0)
{
    int *new_var;
    Save_SetResumePoint(0, -1, -1);
    new_var = &g_Checkpoint;
    memcpy(new_var, (&g_Save) + 0x5C, &D_339D8);
}
}
