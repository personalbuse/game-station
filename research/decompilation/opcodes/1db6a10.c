
void FUN_01eb6a10(long param_1,uint param_2)

{
  ulong uVar1;
  undefined1 uVar2;
  
  if ((*(char *)(param_1 + 0x48d88) != '\b') && (*(char *)(param_1 + 0x48d88) != '\x03')) {
    uVar1 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
    uVar2 = 7;
    if ((uVar1 & 3) == 0) {
      uVar2 = 1;
    }
    *(undefined1 *)(param_1 + 0x48d88) = uVar2;
    *(ulong *)(param_1 + 0x48d80) = uVar1;
  }
  return;
}

