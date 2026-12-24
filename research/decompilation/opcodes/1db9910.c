
void FUN_01eb9910(long param_1,uint param_2)

{
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) =
       (long)((int)(short)param_2 + *(int *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8)));
  return;
}

