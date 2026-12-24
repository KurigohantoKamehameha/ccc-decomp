extern "C" int Event_Open(int);

extern "C" void Event_Setup(int a)
{
    Event_Open(a);
}
