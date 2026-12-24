
void FUN_0205e990(long param_1,uint param_2)

{
  *(undefined1 *)
   (((ulong)(param_2 >> 7 & 0xf) ^ 0xf) + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0) + param_1) =
       *(undefined1 *)
        (param_1 + 0x1020 +
        (ulong)((int)(char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) +
                *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) & 0xfff));
  return;
}

