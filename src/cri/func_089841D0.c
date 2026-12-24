int func_089841D0(const char *text, int length, int *used)
{
  int i;
  int value = 0;
  char digit;
  for (i = 0; i < length; i++)
  {
    if (text[i] >= '0' && text[i] <= '9')
      digit = text[i] - '0';
    else if (text[i] >= 'a' && text[i] <= 'f')
      digit = text[i] - 0x57;
    else if (text[i] >= 'A' && text[i] <= 'F')
      digit = text[i] - 0x37;
    else
      break;
    value = (value << 4) + (digit & 0xF);
  }
  *used = i;
  return value;
}
