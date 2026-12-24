
extern "C" {
void BgField_PlayAllModels(void *, int);

extern "C" int BgField_Get(void);

void BgField_PlayAllCurrentModels(int arg0)
{
    int new_var;
    int temp_v0;
    new_var = arg0 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_PlayAllModels((void *)temp_v0, new_var);
    }
}
}
