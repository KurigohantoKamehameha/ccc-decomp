extern "C" {
extern char g_HeapSound[], g_HeapNewWork[], g_HeapSystem[], g_HeapGame[], g_HeapMaster[], g_HeapServant[], g_HeapCri[];
extern char D_089BDF68[1], D_089BDF70[1], D_089BDF78[1], D_089BDF80[1], D_089BDFA4[1], D_089BDFAC[1], D_089BDFCC[1],
    D_089BDFD4[1], D_089BDFDC[1], D_089BDFE0[1];
void Heap_Create(char *, const char *, int, int);
int sprintf(char *, const char *, ...);

void Heap_InitAll(int sysSize, int gameSize, int soundSize, int masterSize, int servantSize, int newWorkSize, int criSize, int arg7)
{
    char buf[128];
    if (0 < soundSize)
        Heap_Create(g_HeapSound, D_089BDF68, soundSize, 0);
    if (0 < newWorkSize)
        Heap_Create(g_HeapNewWork, D_089BDF70, newWorkSize, 0);
    if (0 < sysSize)
        Heap_Create(g_HeapSystem, D_089BDF78, sysSize, 0);
    else
        sprintf(buf, D_089BDF80, sysSize);
    if (0 < gameSize)
        Heap_Create(g_HeapGame, D_089BDFA4, gameSize, 0);
    else
        sprintf(buf, D_089BDFAC, gameSize);
    if (0 < masterSize)
        Heap_Create(g_HeapMaster, D_089BDFCC, masterSize, 0);
    else
        sprintf(buf, D_089BDFAC, masterSize);
    if (0 < servantSize)
        Heap_Create(g_HeapServant, D_089BDFD4, servantSize, 0);
    else
        sprintf(buf, D_089BDFAC, servantSize);
    if (0 < criSize)
        Heap_Create(g_HeapCri, D_089BDFDC, criSize, 0);
    else
        sprintf(buf, D_089BDFE0, criSize);
}
}
