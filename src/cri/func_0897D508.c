extern int D_08AF1508;

char *func_0897D508(char *out, unsigned size, const char *in, unsigned length)
{
    unsigned i;
    if (in == 0 || out == 0)
        return 0;
    if (size < length)
        return 0;
    for (i = 0; i < length; i++) {
        if (in[i] == '\\' && D_08AF1508 == 0)
            out[i] = '/';
        else
            out[i] = in[i];
    }
    return out;
}
