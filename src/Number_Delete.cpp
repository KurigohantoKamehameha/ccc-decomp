struct Number {
    char data;
    ~Number();
};

extern "C" Number *g_Number;

inline Number *Number_Get(void)
{
    if (g_Number)
        return g_Number;
    return 0;
}

extern "C" void Number_Delete(void)
{
    if (g_Number) {
        delete Number_Get();
        g_Number = 0;
    }
}
