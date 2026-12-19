extern "C" {

struct V3 { float x, y, z; };
struct S { char pad[0x330]; float x, y, z; };
extern S *D_08A27468;
V3 *func_089409C8(V3 *out) {
    if (out && D_08A27468) {
        V3 v;
        V3 *pv = &v;
        v.x = D_08A27468->x;
        v.y = D_08A27468->y;
        v.z = D_08A27468->z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}

}
