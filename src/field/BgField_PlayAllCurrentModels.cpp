
extern "C" {
void BgField_PlayAllModels(void *, int);

extern "C" int BgField_Get(void);

void BgField_PlayAllCurrentModels(int back)
{
    int flag;
    int bgField;
    flag = back & 0xFF;
    bgField = BgField_Get();
    if (bgField != 0) {
        BgField_PlayAllModels((void *)bgField, flag);
    }
}
}
