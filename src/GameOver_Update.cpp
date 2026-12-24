extern "C" int GameOver_IsDone();
extern "C" int GameFlow_Get();
extern "C" int GameFlow_RequestNext(int);

extern "C" void GameOver_Update(void)
{
    int r0 = GameOver_IsDone();
    if (r0 == 0) {
        return;
    }
    int r1 = GameFlow_Get();
    GameFlow_RequestNext(r1);
    return;
}
