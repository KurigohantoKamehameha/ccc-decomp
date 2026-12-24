extern "C" int Actor_GetAccessoryFlags();
extern "C" int Actor_HasAccessory(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int result = Actor_GetAccessoryFlags();
    if ((result & 1) == 0) {
        return 0;
    }
    return 1;
}
