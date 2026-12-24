extern "C" int Event_Close();

extern "C" void Event_CloseCurrent(void)
{
    Event_Close();
}
