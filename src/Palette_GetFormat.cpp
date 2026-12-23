struct H { unsigned short h0; };
extern "C" int Palette_GetFormat(H* h){ int r = -1; if (h) { switch (h->h0) { case 0: r = 1; break; case 1: r = 0; break; case 2: r = 2; break; case 3: r = 3; break; } } return r; }
