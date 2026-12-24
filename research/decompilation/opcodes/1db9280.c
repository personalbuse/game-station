
void FUN_01eb9280(long param_1,uint param_2)

{
  long lVar1;
  
  lVar1 = ((*(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) << 0x1d) >> 0x1d) *
          *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  *(long *)(param_1 + 0x48da0) = (long)(int)lVar1;
  *(long *)(param_1 + 0x48da8) = lVar1 >> 0x20;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 4;
  return;
}

