
void FUN_0212dc70(long param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = *(int *)(param_1 + 0x8700);
  uVar3 = iVar1 + 8;
  if (*(char *)(param_1 + 0x46ec) == '\x03') {
    uVar3 = *(int *)(param_1 + 0x46e8) + 4;
  }
  iVar2 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  *(uint *)(param_1 + 0x45dc) = uVar3 & 0xfff;
  if (*(char *)(param_1 + 0x46ec) != '\x03') {
    if (-1 < iVar2) {
      *(undefined1 *)(param_1 + 0x46ec) = 2;
      return;
    }
    *(undefined1 *)(param_1 + 0x46ec) = 1;
    uVar3 = iVar1 + (short)param_2 * 4 + 4;
    *(uint *)(param_1 + 0x46e8) = uVar3;
    if (((iVar1 + 0xffcU ^ uVar3) & 0xffc) == 0) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      return;
    }
  }
  return;
}

