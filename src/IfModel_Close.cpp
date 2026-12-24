struct B {
    char pad[0x44];
    virtual ~B();
};

extern "C" B *g_IfModel;

extern "C" void IfModel_Close(void)
{
    if (g_IfModel) {
        delete g_IfModel;
        g_IfModel = 0;
    }
}
