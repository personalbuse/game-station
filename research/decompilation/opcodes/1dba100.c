
void FUN_01eba100(long param_1,uint param_2)

{
  long *plVar1;
  long lVar2;
  long lVar3;
  
  lVar2 = *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  plVar1 = (long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  lVar3 = *plVar1;
  *(long *)(param_1 + 0x48da0) = lVar2 * *plVar1;
  *(long *)(param_1 + 0x48da8) = SUB168(SEXT816(lVar2) * SEXT816(lVar3),8);
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 7;
  return;
}

