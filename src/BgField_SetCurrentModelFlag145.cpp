
extern "C" {
void BgField_SetModelFlag145(void *, int, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentModelFlag145(int arg0, int arg1)
{
    int new_var;
    int temp_v0;
    new_var = arg1 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetModelFlag145((void *)temp_v0, arg0, new_var);
    }
}
}
