extern "C" void TexBankEntry_Reset(int *p)
{
    if (p) {
        p[0] = -1;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
}
