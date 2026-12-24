
void FUN_0205fce0(long param_1,uint param_2)

{
  uint uVar1;
  
  if (*(char *)(param_1 + 0x46ec) == '\x03') {
    uVar1 = *(int *)(param_1 + 0x46e8) + 4;
  }
  else {
    *(undefined1 *)(param_1 + 0x46ec) = 1;
    *(undefined4 *)(param_1 + 0x46e8) =
         *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
    uVar1 = *(int *)(param_1 + 0x8700) + 8;
  }
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 9 & 0x7c)) = uVar1 & 0xfff;
  return;
}

