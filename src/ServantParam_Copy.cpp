extern "C" {
extern int g_ServantParamTbl;
int ServantParam_SetLevel(...);
int memcpy(...);

unsigned int ServantParam_Copy(void *param_1, unsigned int param_2, unsigned int level)
{
    int new_var;
    new_var = 0x46;
    memcpy(param_1, (void *)(g_ServantParamTbl + ((param_2 + (-0x28)) * new_var)), 0x46);
    ServantParam_SetLevel(level, param_1);
    return 1;
}
}
