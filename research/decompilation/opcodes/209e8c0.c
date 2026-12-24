
void FUN_0219e8c0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpmullw_avx(auVar1,auVar4);
  auVar2 = vpmulhw_avx(auVar4,auVar1);
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x46c0);
  auVar4._0_2_ = auVar3._0_2_ + auVar1._0_2_;
  auVar4._2_2_ = auVar3._2_2_ + auVar1._2_2_;
  auVar4._4_2_ = auVar3._4_2_ + auVar1._4_2_;
  auVar4._6_2_ = auVar3._6_2_ + auVar1._6_2_;
  auVar4._8_2_ = auVar3._8_2_ + auVar1._8_2_;
  auVar4._10_2_ = auVar3._10_2_ + auVar1._10_2_;
  auVar4._12_2_ = auVar3._12_2_ + auVar1._12_2_;
  auVar4._14_2_ = auVar3._14_2_ + auVar1._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar4;
  auVar1 = vpaddusw_avx(auVar1,auVar3);
  auVar3 = vpcmpeqw_avx(auVar1,auVar4);
  auVar1._0_2_ = auVar2._0_2_ + *(short *)(param_1 + 0x46d0) + auVar3._0_2_;
  auVar1._2_2_ = auVar2._2_2_ + *(short *)(param_1 + 0x46d2) + auVar3._2_2_;
  auVar1._4_2_ = auVar2._4_2_ + *(short *)(param_1 + 0x46d4) + auVar3._4_2_;
  auVar1._6_2_ = auVar2._6_2_ + *(short *)(param_1 + 0x46d6) + auVar3._6_2_;
  auVar1._8_2_ = auVar2._8_2_ + *(short *)(param_1 + 0x46d8) + auVar3._8_2_;
  auVar1._10_2_ = auVar2._10_2_ + *(short *)(param_1 + 0x46da) + auVar3._10_2_;
  auVar1._12_2_ = auVar2._12_2_ + *(short *)(param_1 + 0x46dc) + auVar3._12_2_;
  auVar1._14_2_ = auVar2._14_2_ + *(short *)(param_1 + 0x46de) + auVar3._14_2_;
  auVar3 = vpcmpeqd_avx(auVar3,auVar3);
  auVar1 = vpsubw_avx(auVar1,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar1;
  auVar3 = vpunpcklwd_avx(auVar4,auVar1);
  auVar1 = vpunpckhwd_avx(auVar4,auVar1);
  auVar1 = vpackssdw_avx(auVar3,auVar1);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

