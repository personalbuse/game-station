
void FUN_0219e3b0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpaddusw_avx(auVar1,auVar4);
  auVar2._0_2_ = auVar1._0_2_ + auVar4._0_2_;
  auVar2._2_2_ = auVar1._2_2_ + auVar4._2_2_;
  auVar2._4_2_ = auVar1._4_2_ + auVar4._4_2_;
  auVar2._6_2_ = auVar1._6_2_ + auVar4._6_2_;
  auVar2._8_2_ = auVar1._8_2_ + auVar4._8_2_;
  auVar2._10_2_ = auVar1._10_2_ + auVar4._10_2_;
  auVar2._12_2_ = auVar1._12_2_ + auVar4._12_2_;
  auVar2._14_2_ = auVar1._14_2_ + auVar4._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar2;
  auVar1 = vpcmpeqw_avx(auVar3,auVar2);
  auVar3 = vpcmpeqd_avx(auVar3,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x4660) = auVar1 ^ auVar3;
  *(undefined1 (*) [16])(param_1 + 0x4670) = (undefined1  [16])0x0;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar2;
  return;
}

