extern "C" int Event_Open(int, int, int, int);

extern "C" int Event_Setup(int a, int b, int c, int d)
{
    return Event_Open(a, b, c, d);
}
