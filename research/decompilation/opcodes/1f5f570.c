
void FUN_0205f570(long param_1,uint param_2)

{
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 9 & 0x7c)) =
       *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) >> (param_2 >> 6 & 0x1f);
  return;
}

