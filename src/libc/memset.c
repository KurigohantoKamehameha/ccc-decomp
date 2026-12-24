void *memset(void *target, int value, unsigned size)
{
    char *cursor = (char *)target;
    unsigned word, count;
    if (size >= 8) {
        word = value & 0xFF;
        word |= word << 8;
        word |= word << 16;
        while ((int)cursor % 4) {
            *cursor++ = value;
            size--;
        }
        for (count = size >> 5; count != 0; count--) {
            ((unsigned *)cursor)[0] = word;
            ((unsigned *)cursor)[1] = word;
            ((unsigned *)cursor)[2] = word;
            ((unsigned *)cursor)[3] = word;
            ((unsigned *)cursor)[4] = word;
            ((unsigned *)cursor)[5] = word;
            ((unsigned *)cursor)[6] = word;
            ((unsigned *)cursor)[7] = word;
            cursor += 32;
        }
        size &= 31;
        for (count = size >> 2; count != 0; count--) {
            *(unsigned *)cursor = word;
            cursor += 4;
        }
        size &= 3;
    }
    for (; size != 0; size--)
        *cursor++ = value;
    return target;
}
