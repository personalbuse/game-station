
void FUN_01eba610(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  
  auVar1._8_8_ = 0;
  auVar1._0_8_ = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  auVar2._8_8_ = 0;
  auVar2._0_8_ = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  *(undefined1 (*) [16])(param_1 + 0x48da0) = auVar1 * auVar2;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 7;
  return;
}

