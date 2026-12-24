
void FUN_01eb9260(long param_1,uint param_2)

{
  *(undefined8 *)(param_1 + 0x48da0) =
       *(undefined8 *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  return;
}

