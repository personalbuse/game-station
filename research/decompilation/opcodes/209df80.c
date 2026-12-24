
void FUN_0219df80(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  
  auVar1 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = vpblendvb_avx(auVar1,*(undefined1 (*) [16])
                                 (param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0)),
                         *(undefined1 (*) [16])(param_1 + 0x4680));
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

