
extern "C" {
void BgField_SetModelsVisible(void *, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentModelsVisible(int arg0)
{
    int new_var;
    int temp_v0;
    new_var = arg0 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetModelsVisible((void *)temp_v0, new_var);
    }
}
}
