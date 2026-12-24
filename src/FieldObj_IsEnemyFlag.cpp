#ifdef __cplusplus
extern "C" {
#endif
int atoi(int);
int FieldObj_IsEnemyFlagObj();
int strlen(int *);
extern int D_089BDB7C;

int FieldObj_IsEnemyFlag(int arg0)
{
    if (FieldObj_IsEnemyFlagObj() == 0) {
        return -1;
    }
    return atoi(arg0 + strlen(&D_089BDB7C) + 0x140);
}

#ifdef __cplusplus
}
#endif
