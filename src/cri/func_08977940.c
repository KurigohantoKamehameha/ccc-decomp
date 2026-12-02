void func_08977940(char* buf, int n){ unsigned i; buf[0] = '*'; for (i = 0; i < 9; i++) { buf[9 - i] = '0' + n % 10; n /= 10; } buf[10] = 0; }
