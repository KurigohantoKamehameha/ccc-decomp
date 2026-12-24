int strround(char *s, int n)
{
    if (n > 0 && s[--n] >= '5') {
        do {
            s[n--] = '0';
        } while (n > 0 && s[n] == '9');
        if (s[n] == '9')
            return 0;
        s[n]++;
    }
    return 1;
}
