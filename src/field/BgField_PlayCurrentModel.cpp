
extern "C" {
void BgField_PlayModel(void *, int, int);

extern "C" int BgField_Get(void);

void BgField_PlayCurrentModel(int index, int on)
{
    int flag;
    int bgField;
    flag = on & 0xFF;
    bgField = BgField_Get();
    if (bgField != 0) {
        BgField_PlayModel((void *)bgField, index, flag);
    }
}
}
