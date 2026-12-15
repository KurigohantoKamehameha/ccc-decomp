unsigned short func_089097B8(unsigned short c)
{
    unsigned short r;
    if (c == 0xF0F0 || c == 0xF0) r = 0;
    else {
        unsigned char y = (int)((c & 0xF) * 0.299f + ((c >> 4) & 0xF) * 0.587f + ((c >> 8) & 0xF) * 0.114f);
        unsigned char cr = y, cg = y, cb = y;
        int a = (c >> 12) & 0xF;
        r = ((a >> 4) << 12) | ((cb >> 4) << 8) | ((cg >> 4) << 4) | (cr >> 4);
    }
    return r;
}
