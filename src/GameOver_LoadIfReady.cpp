extern "C" int Pak_PendingCount();
extern "C" int GameOver_LoadAssets();

extern "C" int GameOver_LoadIfReady(void *arg0)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return 0;
    }
    GameOver_LoadAssets();
    return 0x1;
}
