extern "C" int Chara_GetKind();
extern "C" int Actor_GetCollisionNode(void)
{
    int result = Chara_GetKind();
    if (result != 2) {
        return 2;
    }
    return 0x384;
}
