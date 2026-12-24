extern "C" {

int memcpy(void *, int *, int *);
extern unsigned char g_Save;
extern int g_Checkpoint;
extern int D_339D8;

void Checkpoint_Restore(void)
{
    memcpy(0x5C + (&g_Save), &g_Checkpoint, &D_339D8);
}
}
