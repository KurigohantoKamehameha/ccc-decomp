extern "C" {

int BgField_PartsEnd(void *arg0)
{
    int temp_v0;
    if (arg0) {
        temp_v0 = *((int *)(((signed char *)arg0) + 0x154));
    } else {
        temp_v0 = *((int *)(((signed char *)arg0) + 0x154));
    }
    if ((((int)(temp_v0 - (*((int *)(((signed char *)arg0) + 0x150))))) / 48) == 0) {
        return 0;
    }
    return temp_v0;
}
}
