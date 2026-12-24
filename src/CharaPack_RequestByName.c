typedef unsigned char undefined1;
typedef unsigned int undefined4;
extern char s_pack_chara_pack_s_1d[1];
extern char s_pack_chara_pack_s[1];
int CharaPack_Request();
int sprintf();
int memset();
void CharaPack_RequestByName(int param_1, int param_2, int param_3)
{
  undefined1 auStack_110[256];
  memset(auStack_110, 0, 0xff);
  if (!(param_3 == (-1)))
  {
    sprintf(auStack_110, s_pack_chara_pack_s_1d, (param_2 * 5) + 0x8b64458, *((undefined4 *) (param_1 + 0x88)));
  }
  else
  {
    sprintf(auStack_110, s_pack_chara_pack_s, ((*((int *) (param_1 + 0x7c))) * 5) + 0x8b64458);
  }
  *((int *) (param_1 + 0x7c)) = param_2;
  *((undefined1 *) (param_1 + 0xaf)) = 1;
  CharaPack_Request(param_1);
  *((undefined4 *) (param_1 + 0x70)) = 2;
  return;
}
