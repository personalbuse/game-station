
void FUN_01eb75b0(long param_1,uint param_2)

{
  int iVar1;
  ulong uVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  uVar2 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  iVar3 = (int)uVar2;
  if (iVar1 == 0) {
    *(ulong *)(param_1 + 0x48da0) = (ulong)(iVar3 < 0) * 2 + -1;
    *(long *)(param_1 + 0x48da8) = (long)iVar3;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
    return;
  }
  if ((iVar1 == -1) && (SBORROW4(0,iVar3))) {
    *(undefined8 *)(param_1 + 0x48da0) = 0xffffffff80000000;
  }
  else {
    uVar2 = (ulong)(uint)(iVar3 >> 0x1f) << 0x20 | uVar2 & 0xffffffff;
    *(long *)(param_1 + 0x48da0) = (long)(int)((long)uVar2 / (long)iVar1);
    if (iVar1 != -1) {
      *(long *)(param_1 + 0x48da8) = (long)(int)((long)uVar2 % (long)iVar1);
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      return;
    }
  }
  *(undefined8 *)(param_1 + 0x48da8) = 0;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
  return;
}

