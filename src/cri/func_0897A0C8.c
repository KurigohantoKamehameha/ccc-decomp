int func_0897A0C8(unsigned flags, unsigned mode, int busy)
{
    if (!(flags & 0x20))
        return 0;
    return ((mode >> 5) & 1) & (busy == 0);
}
