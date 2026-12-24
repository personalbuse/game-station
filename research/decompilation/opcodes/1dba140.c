
void FUN_01eba140(long param_1,uint param_2)

{
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) =
       *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) <<
       ((ulong)*(byte *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8)) & 0x3f);
  return;
}

