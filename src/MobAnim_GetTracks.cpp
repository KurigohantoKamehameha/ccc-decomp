struct MobAnim;
extern "C" char *MobAnim_GetTracks(MobAnim *mobAnim)
{
    char *p = (char *)mobAnim;
    unsigned int off = 16;
    return p + off;
}
