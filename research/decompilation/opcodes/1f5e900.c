
void FUN_0205e900(long param_1,uint param_2)

{
  if (*(char *)(param_1 + 0x46ec) == '\x03') {
    *(uint *)(param_1 + 0x45dc) = *(int *)(param_1 + 0x46e8) + 4U & 0xfff;
    return;
  }
  *(undefined1 *)(param_1 + 0x46ec) = 1;
  *(uint *)(param_1 + 0x46e8) =
       (*(int *)(param_1 + 0x8700) + 4U & 0xf0000000) + (param_2 & 0x3ffffff) * 4;
  *(uint *)(param_1 + 0x45dc) = *(int *)(param_1 + 0x8700) + 8U & 0xfff;
  return;
}

