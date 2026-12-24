
void FUN_01eb9180(long param_1,uint param_2)

{
  ulong uVar1;
  undefined1 uVar2;
  
  if ((*(char *)(param_1 + 0x48d88) != '\x03') && (*(char *)(param_1 + 0x48d88) != '\b')) {
    uVar1 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
    uVar2 = 7;
    if ((uVar1 & 3) == 0) {
      uVar2 = 1;
    }
    *(undefined1 *)(param_1 + 0x48d88) = uVar2;
    *(ulong *)(param_1 + 0x48d80) = uVar1;
    *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) = *(long *)(param_1 + 0x48d90) + 8;
    return;
  }
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) = *(long *)(param_1 + 0x48d80) + 4;
  return;
}

