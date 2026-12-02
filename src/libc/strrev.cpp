extern "C" char *strrev(char *s){ int i, j; char c; for (j = 0; s[j]; j++); for (i = 0, j--; i < j; i++, j--) { c = s[i]; s[i] = s[j]; s[j] = c; } return s; }
