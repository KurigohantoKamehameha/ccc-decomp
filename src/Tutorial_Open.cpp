extern "C" int Mem_New(int);
extern "C" int Tutorial_Ctor(int, int);

extern "C" void Tutorial_Open(int p0)
{
    int result = Mem_New(0x6C);
    if (result == 0) {
        return;
    }
    Tutorial_Ctor(result, p0);
}
