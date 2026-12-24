extern "C" int Event_Close(int, int, int, int);

extern "C" void Event_CloseCurrent(int a, int b, int c, int d)
{
    Event_Close(a, b, c, d);
}
