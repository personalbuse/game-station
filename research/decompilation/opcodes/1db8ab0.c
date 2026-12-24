
void FUN_01eb8ab0(long param_1,uint param_2)

{
  *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) =
       (ulong)(*(uint *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8)) & param_2 & 0xffff);
  return;
}

