
void FUN_0205fde0(long param_1,uint param_2)

{
  *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 9 & 0x7c)) =
       *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) <<
       (*(byte *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) & 0x1f);
  return;
}

