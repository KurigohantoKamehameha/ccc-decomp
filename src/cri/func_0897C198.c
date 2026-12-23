int func_0897C198(unsigned state, int error)
{
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (error == -11)
            return 3;
        return error == -12 ? 1 : 2;
    case 5:
    case 6:
        return 1;
    default:
        return 0;
    }
}
