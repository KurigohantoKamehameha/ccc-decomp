extern int func_08980C10(char, char);

int func_08980C78(const char *a, unsigned lengthA, const char *b, unsigned lengthB)
{
    unsigned i;
    int result;
    if (lengthA != lengthB)
        return -2;
    for (i = 0; i < lengthA; i++) {
        result = func_08980C10(a[i], b[i]);
        if (result != 0)
            return result;
    }
    return 0;
}
