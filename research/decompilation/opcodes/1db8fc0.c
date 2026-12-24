
void FUN_01eb8fc0(long param_1,uint param_2)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  
  lVar1 = *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  uVar3 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (lVar1 == 0) {
    uVar2 = (long)~uVar3 >> 0x3f | 1;
  }
  else {
    uVar2 = (*(code *)PTR_DAT_0415f5f0)(uVar3,(long)uVar3 >> 0x3f,lVar1,lVar1 >> 0x3f);
    uVar3 = uVar3 - uVar2 * lVar1;
  }
  *(ulong *)(param_1 + 0x48da0) = uVar2;
  *(ulong *)(param_1 + 0x48da8) = uVar3;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x44;
  return;
}

