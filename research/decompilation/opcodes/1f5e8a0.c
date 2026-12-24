
void FUN_0205e8a0(long param_1,uint param_2)

{
  *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 9 & 0x7c)) =
       *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) +
       *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  return;
}

