extern "C" {

int memset(void *, int, int);
int memcpy(void *, int, int);
extern int g_EnemyParamTbl;

int EnemyParam_Copy(void *arg0, int arg1)
{
    short temp_a0;
    short temp_a1;
    if (arg1 < 0x96) {
        memset(arg0, 0, 0x58);
        return 0;
    }
    temp_a0 = 0x48;
    memcpy(arg0, g_EnemyParamTbl + ((arg1 - 0x96) * temp_a0), 0x48);
    temp_a0 = *((short *)(((signed char *)arg0) + 0x10));
    temp_a1 = *((short *)(((signed char *)arg0) + 0x12));
    *((int *)(((signed char *)arg0) + 0x50)) = (int)temp_a0;
    *((int *)(((signed char *)arg0) + 0x48)) = (int)temp_a0;
    *((int *)(((signed char *)arg0) + 0x54)) = (int)temp_a1;
    *((int *)(((signed char *)arg0) + 0x4C)) = (int)temp_a1;
    return 1;
}
}
