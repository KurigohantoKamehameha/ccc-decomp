extern "C" unsigned int g_MyRoom;

extern "C" int MyRoom_IsClosed(void)
{
    return g_MyRoom < 1;
}
