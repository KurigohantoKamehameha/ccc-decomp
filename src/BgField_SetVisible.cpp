struct BgField;
#ifdef __cplusplus
extern "C" {
#endif
int BgField_HideModel(void *, int);
int BgField_ShowModel(void *, int);

void BgField_SetVisible(BgField *bgField, int arg1)
{
    int temp_a0;
    int var_a0;
    int var_s2;

    var_s2 = 0;
    do {
        if (arg1 != 0) {
            BgField_ShowModel(bgField, var_s2);
        } else {
            BgField_HideModel(bgField, var_s2);
        }
        var_s2 += 1;
    } while (var_s2 < 5);
    temp_a0 = (*(int *)((char *)bgField + 4));
    if (arg1 != 0) {
        var_a0 = temp_a0 & ~2;
    } else {
        var_a0 = temp_a0 | 2;
    }
    (*(int *)((char *)bgField + 4)) = var_a0;
}

#ifdef __cplusplus
}
#endif
