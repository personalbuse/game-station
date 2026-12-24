
void FUN_0212c120(long param_1,uint param_2)

{
  uint uVar1;
  
  if (*(char *)(param_1 + 0x46ec) != '\x03') {
    if (*(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) ==
        *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c))) {
      *(undefined1 *)(param_1 + 0x46ec) = 2;
      return;
    }
    *(undefined1 *)(param_1 + 0x46ec) = 1;
    uVar1 = *(int *)(param_1 + 0x8700) + (short)param_2 * 4 + 4;
    *(uint *)(param_1 + 0x46e8) = uVar1;
    if (((*(int *)(param_1 + 0x8700) + 0xffcU ^ uVar1) & 0xffc) == 0) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      return;
    }
  }
  return;
}

