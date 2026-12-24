
void FUN_01eb7cc0(long param_1,uint param_2)

{
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = (long)(int)(param_2 << 0x10);
  return;
}

