extern const char D_08A25DF8[], D_08A25E0C[], D_08A25E44[], D_08A25E78[], D_08A25EBC[], D_08A25EDC[], D_08A25F00[], D_08A25F18[], D_08A25F34[];

static inline const char *text_of(int code)
{
    switch (code) {
    case 1:
        return D_08A25DF8;
    case 2:
        return D_08A25E0C;
    case 3:
        return D_08A25E44;
    case 4:
        return D_08A25E78;
    case 5:
        return D_08A25EBC;
    case 6:
        return D_08A25EDC;
    case 7:
        return D_08A25F00;
    case 8:
        return D_08A25F18;
    case 9:
        return D_08A25F34;
    default:
        return 0;
    }
}

const char *__0FKerror_text6Nan_error_code(int code)
{
    const char *text = text_of(code);
    return text;
}
