
void FUN_01eba060(long param_1,uint param_2)

{
  ulong uVar1;
  ulong uVar2;
  
  uVar1 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  uVar2 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (uVar1 == 0) {
    *(undefined8 *)(param_1 + 0x48da0) = 0xffffffffffffffff;
    *(ulong *)(param_1 + 0x48da8) = uVar2;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x44;
    return;
  }
  if ((uVar2 | uVar1) >> 0x20 != 0) {
    *(ulong *)(param_1 + 0x48da0) = uVar2 / uVar1;
    *(ulong *)(param_1 + 0x48da8) = uVar2 % uVar1;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x44;
    return;
  }
  *(ulong *)(param_1 + 0x48da0) = (uVar2 & 0xffffffff) / (uVar1 & 0xffffffff);
  *(ulong *)(param_1 + 0x48da8) = (uVar2 & 0xffffffff) % (uVar1 & 0xffffffff);
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x44;
  return;
}

