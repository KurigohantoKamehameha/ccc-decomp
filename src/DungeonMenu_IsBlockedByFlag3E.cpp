

#ifdef __cplusplus
extern "C" {
#endif

int DungeonMenu_IsBlockedByFlag3E(int arg0, int arg1)
{
    if ((((arg0 << 0x10) | arg1) == 0x10003) && (Flag_Get(0x3E) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
