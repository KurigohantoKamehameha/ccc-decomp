
extern "C" {
void BgField_SetModelsVisible(void *, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentModelsVisible(int visible)
{
    int flag;
    int bgField;
    flag = visible & 0xFF;
    bgField = BgField_Get();
    if (bgField != 0) {
        BgField_SetModelsVisible((void *)bgField, flag);
    }
}
}
