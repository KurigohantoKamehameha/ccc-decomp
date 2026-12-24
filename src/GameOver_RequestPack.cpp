extern "C" char D_08A210E0[];
extern "C" int Pak_Request(void *, int, int, int, int);

extern "C" int GameOver_RequestPack(void)
{
    int r0 = Pak_Request((&D_08A210E0), 0, -1, 0, 0);
    return r0;
}
