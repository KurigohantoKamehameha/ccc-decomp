
extern "C" {
void BgField_SetShapeVisible(void *, int, int, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentShapeVisible(int arg0, int arg1, int arg2)
{
    int new_var;
    int temp_v0;
    new_var = arg2 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetShapeVisible((void *)temp_v0, arg0, arg1, new_var);
    }
}
}
