extern void *memcpy(void *, const void *, unsigned);

// Room for the separators that are added to the digits
#define EXTRA_ROOM 10

struct NumberScan {
    int state;
    const char *dot;
};

char *add_separators(char *buf, const char *s, const char *e, int *len)
{
    int size = e - s + EXTRA_ROOM;
    char tmp[size];
    char *p = (char *)(size + (int)tmp) - 1;
    int digits = 0;
    struct NumberScan scan;
    const char *q;

    if (buf == 0 || s == 0 || e == 0)
        return 0;
    scan.state = 0;
    scan.dot = e;
    for (q = s; q <= e && scan.state != 2; q++) {
        switch (*q) {
        case '.':
            scan.dot = q;
            if (scan.state == 0)
                scan.state = 1;
            break;
        case 'e':
        case 'E':
            scan.state = 2;
            break;
        }
    }
    if (scan.state == 2)
        return (char *)s;
    for (q = e; s < q; q--) {
        *p-- = *q;
        if (q <= scan.dot) {
            if (digits % 3 == 0 && digits != 0) {
                *p-- = ',';
                size++;
            }
            digits++;
        }
    }
    *p = *q;
    size -= EXTRA_ROOM;
    memcpy(buf, p, size);
    *len = size;
    return buf;
}
