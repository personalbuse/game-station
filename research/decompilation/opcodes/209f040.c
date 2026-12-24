
void FUN_0219f040(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 in_ZMM1 [64];
  
  auVar2 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar2 = vpand_avx(auVar2,*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0))
                    );
  auVar1 = vpcmpeqd_avx(in_ZMM1._0_16_,in_ZMM1._0_16_);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar2 ^ auVar1;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar2 ^ auVar1;
  return;
}

