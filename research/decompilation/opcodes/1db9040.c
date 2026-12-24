
void FUN_01eb9040(long param_1,uint param_2)

{
  uint uVar1;
  ulong uVar2;
  
  uVar1 = *(uint *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  uVar2 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (uVar1 != 0) {
    uVar2 = uVar2 & 0xffffffff;
    *(long *)(param_1 + 0x48da0) = (long)(int)(uVar2 / uVar1);
    *(long *)(param_1 + 0x48da8) = (long)(int)(uVar2 % (ulong)uVar1);
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
    return;
  }
  *(undefined8 *)(param_1 + 0x48da0) = 0xffffffffffffffff;
  *(long *)(param_1 + 0x48da8) = (long)(int)uVar2;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
  return;
}

