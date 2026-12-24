#ifdef __cplusplus
extern "C" {
#endif
int memcpy(int, int, int);
int strlen(int);

void Install_SetTitleId(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy(arg0 + 0x34, arg1, strlen(arg1));
    }
}

#ifdef __cplusplus
}
#endif
