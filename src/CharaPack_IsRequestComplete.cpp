struct CharaPackInfo;
extern "C" int Pak_PendingCount(int, int, int, int);

extern "C" int CharaPack_IsRequestComplete(CharaPackInfo *charaPackInfo, int b, int c, int d)
{
    if (!Pak_PendingCount((int)charaPackInfo, b, c, d))
        return 1;
    return 0;
}
