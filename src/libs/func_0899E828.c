void func_0899E828(int volume, int level, int pan, int offset, int *left, int *right)
{
    int position = pan + offset - 0x40;
    position = position > 0 ? position : 0;
    position = position < 0x7F ? position : 0x7F;
    if (position == 0) {
        *left = volume;
        *right = 0;
    } else if (position < 0x40) {
        *left = volume;
        *right = (unsigned)(volume * position) >> 6;
    } else if (position > 0x40) {
        *left = (unsigned)(volume * (0x7F - position)) >> 6;
        *right = volume;
    } else {
        *left = volume;
        *right = volume;
    }
    *left = (unsigned)(*left * level) / 0x7F;
    *right = (unsigned)(*right * level) / 0x7F;
}
