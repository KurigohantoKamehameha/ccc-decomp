int func_08978C68(const char *path, int *device)
{
    if (path[0] == 'u') {
        if (path[1] == 'm' && path[2] == 'd') {
            *device = 0;
            return 0;
        }
    } else if (path[0] == 'd') {
        if (path[1] == 'i' && path[2] == 's' && path[3] == 'c') {
            *device = 0;
            return 0;
        }
    } else if (path[0] == 'h') {
        if (path[1] == 'o' && path[2] == 's' && path[3] == 't') {
            *device = 1;
            return 0;
        }
    } else if (path[0] == 'm') {
        if (path[1] == 's') {
            *device = 2;
            return 0;
        }
    }
    *device = -1;
    return -1;
}
