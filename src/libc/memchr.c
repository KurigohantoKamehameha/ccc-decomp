void *memchr(const void *source, int value, unsigned size)
{
    const unsigned char *cursor = (const unsigned char *)source;
    const unsigned *words;
    unsigned mask, i, j;
    value &= 0xFF;
    if (size >= 4 && ((unsigned)cursor & 3) == 0) {
        words = (const unsigned *)cursor;
        mask = 0;
        for (i = 0; i < 4; i++)
            mask = (mask << 8) + value;
        while (size >= 4) {
            unsigned word = *words ^ mask;
            if (((word - 0x01010101) & ~word) & 0x80808080) {
                cursor = (const unsigned char *)words;
                for (j = 0; j < 4; j++) {
                    if (*cursor == value)
                        return (void *)cursor;
                    cursor++;
                }
            }
            size -= 4;
            words++;
        }
        cursor = (const unsigned char *)words;
    }
    while (size--) {
        if (*cursor == value)
            return (void *)cursor;
        cursor++;
    }
    return 0;
}
