extern "C" int Event_Open(int);

extern "C" int Event_Setup(int a)
{
    return Event_Open(a);
}
