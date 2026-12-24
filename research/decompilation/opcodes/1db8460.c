
void FUN_01eb8460(long param_1,uint param_2)

{
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) =
       (long)(int)(*(uint *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) >>
                  (param_2 >> 6 & 0x1f));
  return;
}

