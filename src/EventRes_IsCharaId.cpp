extern "C" {

extern int EventRes_IsCharaId(void *t, int x)
{
    int r = 0;
    int new_var;
    new_var = x;
    if ((new_var >= 0) && (new_var < 0x61)) {
        r = 1;
    }
    return r;
}
}
