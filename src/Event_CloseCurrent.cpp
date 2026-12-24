extern "C" int Event_Close(int, int, int, int);

extern "C" int Event_CloseCurrent(int a, int b, int c, int d)
{
    return Event_Close(a, b, c, d);
}
