extern "C" {

typedef int s32;
typedef signed char s8;
int MovieFlags_Lock(void *);
int MovieFlags_Unlock(void *);

s32 MovieFlags_Set(void *arg0, s32 arg1)
{
    int new_var;
    new_var = 0;
    MovieFlags_Lock(arg0);
    *((s32 *)(((s8 *)arg0) + 4)) = (s32)((*((s32 *)(((s8 *)arg0) + 4))) | arg1);
    MovieFlags_Unlock(arg0);
    return new_var;
}
}
