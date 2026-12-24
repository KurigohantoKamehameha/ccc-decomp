extern "C" {

int MovieFlags_Lock(void *);
int MovieFlags_Unlock(void *);

int MovieFlags_Set(void *arg0, int arg1)
{
    int new_var;
    new_var = 0;
    MovieFlags_Lock(arg0);
    *((int *)(((signed char *)arg0) + 4)) = (int)((*((int *)(((signed char *)arg0) + 4))) | arg1);
    MovieFlags_Unlock(arg0);
    return new_var;
}
}
