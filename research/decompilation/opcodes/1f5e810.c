
void FUN_0205e810(long param_1,uint param_2)

{
  *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) =
       (int)*(char *)(param_1 + 0x1020 +
                     (ulong)(*(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) + param_2
                            & 0xfff));
  return;
}

