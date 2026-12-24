extern "C" {

int BgField_AnimPartsEnd(void *arg0)
{
    int new_var2[2];
    new_var2[1] = *((int *)(((signed char *)arg0) + 0x160));
    if ((((int)(new_var2[1] - (*((int *)(((signed char *)arg0) + 0x15C))))) / 608) == 0) {
        new_var2[0] = 0;
        return new_var2[0];
    }
    return new_var2[1];
}
}
