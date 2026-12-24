int func_08980C10(char a, char b);

int func_08980DCC(const char *path, const char *dir, const char *name)
{
    int i, r, j;

    if (path == 0)
        return -1;
    i = (func_08980C10(path[0], '/') == 0);
    if (dir == 0)
        goto compareName;
    if (dir[0] == 0)
        goto compareName;
    {
        char c;

        j = (dir[0] == '/');
        for (;;) {
            c = dir[j];
            r = func_08980C10(path[i], c);
            j++;
            if (r != 0)
                break;
            i++;
        }
        if (r > 0) {
            if (c != 0)
                goto differs;
        } else {
        differs:
            return r;
        }
        r = func_08980C10(path[i], '/');
        if (r != 0)
            return r;
        i++;
    }
compareName:
    {
        char c, d;

        j = 0;
        do {
            r = func_08980C10(d = path[i++], c = name[j++]);
            if (r != 0)
                return r;
        } while (d | c);
    }
    return 0;
}
