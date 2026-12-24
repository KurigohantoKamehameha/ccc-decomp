int func_089864D0(void *table, int index, int column);
int func_089819A0(void *table, int id, int count)
{
    unsigned short low = 0, high = count, middle; int value;
    if (count <= 0) return 0x80000000;
    for (;;) {
        middle = (low + high) / 2;
        value = func_089864D0(table, middle, 0);
        if (value == id) return middle;
        if (low >= high) break;
        if (value > id) { if (middle != 0) { if (middle == low) break; middle--; } high = middle; } else low = middle + 1;
    }
    if (middle >= count) middle = count - 1;
    if (low == 0) { if (id < value) return 0x80000000; }
    if (middle != 0) { value = func_089864D0(table, middle, 0); if (id < value) middle--; }
    return ~middle;
}
