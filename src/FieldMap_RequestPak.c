typedef struct MapState {
    char pad[0x78];
    int map;
} MapState;

extern char D_089B10D0[1];
int sprintf(char *, const char *, ...);
void Pak_Request(char *, int, int, int, int);

void FieldMap_RequestPak(MapState *state, int map)
{
    char path[256];
    sprintf(path, D_089B10D0, map);
    Pak_Request(path, 0, -1, 0, 0);
    state->map = map;
}
