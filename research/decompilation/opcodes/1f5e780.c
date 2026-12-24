
void FUN_0205e780(long param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 9 & 0x7c)) = uVar1 >> (uVar1 & 0x1f);
  return;
}

