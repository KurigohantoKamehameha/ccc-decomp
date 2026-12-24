extern "C" {

void *ServantParam_Ctor(void *);
extern unsigned char g_Save;
extern int g_SnapshotServantParam;
extern int D_08B2A6A0;
extern int D_08B5C724;

void ServantParam_StaticInit(void)
{
    ServantParam_Ctor((&g_Save) + 0xEB0);
    ServantParam_Ctor(&g_SnapshotServantParam);
    ServantParam_Ctor(&D_08B2A6A0);
    ServantParam_Ctor(&D_08B5C724);
}
}
