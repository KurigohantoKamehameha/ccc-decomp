extern "C" void Binder_RequestSwitch(unsigned char);

extern "C" void Binder_UseSavedData(unsigned char x)
{
    Binder_RequestSwitch(x);
}
