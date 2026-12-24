#ifdef __cplusplus
extern "C" {
#endif
int Equip_GetSlot0();
int Equip_GetSlot1();
int Equip_IsSame(int, int);

int Equip_IsEquipped(int arg0)
{
    int temp_s1;
    int temp_s2;

    if ((arg0 != 0) && ((temp_s2 = Equip_GetSlot0(), temp_s1 = Equip_GetSlot1(), (Equip_IsSame(temp_s2, arg0) != 0)) ||
                           (Equip_IsSame(temp_s1, arg0) != 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
