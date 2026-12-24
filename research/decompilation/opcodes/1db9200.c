
void FUN_01eb9200(long param_1,uint param_2)

{
  *(undefined8 *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) =
       *(undefined8 *)(param_1 + 0x48da8);
  return;
}

