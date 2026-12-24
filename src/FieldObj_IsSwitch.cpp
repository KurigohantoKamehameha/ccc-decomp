#ifdef __cplusplus
extern "C" {
#endif
int strlen(int *);
int strncmp(int, int *, int);
extern int D_089BDA90;

int FieldObj_IsSwitch(int arg0)
{
    if ((arg0 != 0) && (strncmp(arg0 + 0x120, &D_089BDA90, strlen(&D_089BDA90)) == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
