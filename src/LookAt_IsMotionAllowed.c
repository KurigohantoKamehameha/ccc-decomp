typedef struct {
    int field0;
    void *event;
    char pad[0x270];
    int category;
    int mode;
} State;

int LookAt_IsMotionAllowed(State *state)
{
    if (!state->event) {
        return 0;
    }

    int mode = state->mode;
    int valid = 1;
    switch (mode) {
    case 0x36:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x52:
    case 0x3f0:
        valid = 0;
        break;
    case 0x38:
    case 0x39:
    case 0x3a:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
        break;
    }

    if (state->category == 0x99 && mode >= 0xAB && mode < 0xAE) {
        valid = 0;
    }
    return valid;
}
