
void FUN_0219dec0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  
  auVar1 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = vpand_avx(auVar1,*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0))
                    );
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

