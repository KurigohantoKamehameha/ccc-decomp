typedef int s32;

s32 CharaId_HasAdvanceCam(s32 arg0)
{
    char zero = 0;
    if ((arg0 == 0x11) || (arg0 == 0x12) || (arg0 == 0x13) || (arg0 == 0x14) || (arg0 == 0x26))
        return 1;
    return zero;
}
