extern "C" int Pak_PendingCount();
extern "C" int GameFlow_Get();
extern "C" int GameFlow_CloseLoadState(int);

extern "C" void LoadWait_Update(void)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return;
    }
    int r1 = GameFlow_Get();
    GameFlow_CloseLoadState(r1);
    return;
}
