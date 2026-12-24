
void FUN_01eb93c0(long param_1,uint param_2)

{
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) =
       (long)(int)(*(uint *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) >>
                  (*(byte *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8)) & 0x1f));
  return;
}

