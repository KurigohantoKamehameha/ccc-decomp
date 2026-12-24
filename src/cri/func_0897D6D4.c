int func_0897D6D4(const char *a, const char *b)
{
    int at;
    int i = 0;
    int diff;
    while (1) {
        diff = i;
        if ((a[diff] == '/' && b[diff] == '\\') || (a[diff] == '\\' && b[diff] == '/')) {
            i++;
        } else {
            at = i;
            diff = a[at] - b[at];
            if (diff != 0 || a[at] == 0)
                break;
            i++;
        }
    }
    return diff;
}
