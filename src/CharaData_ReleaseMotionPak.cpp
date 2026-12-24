struct CharacterData;
extern "C" void MotionPak_Release(int);

extern "C" void CharaData_ReleaseMotionPak(CharacterData *characterData, int a, int arg2)
{
    MotionPak_Release(a);
}
