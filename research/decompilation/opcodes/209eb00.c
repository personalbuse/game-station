
void FUN_0219eb00(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar2 = vpmullw_avx(auVar1,auVar4);
  auVar6 = vpmulhuw_avx(auVar1,auVar4);
  auVar4 = vpsraw_avx(auVar4,0xf);
  auVar1 = vpand_avx(auVar4,auVar1);
  auVar3 = vpsubw_avx(auVar6,auVar1);
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x46b0);
  auVar6 = *(undefined1 (*) [16])(param_1 + 0x46c0);
  auVar4._0_2_ = auVar2._0_2_ + auVar1._0_2_;
  auVar4._2_2_ = auVar2._2_2_ + auVar1._2_2_;
  auVar4._4_2_ = auVar2._4_2_ + auVar1._4_2_;
  auVar4._6_2_ = auVar2._6_2_ + auVar1._6_2_;
  auVar4._8_2_ = auVar2._8_2_ + auVar1._8_2_;
  auVar4._10_2_ = auVar2._10_2_ + auVar1._10_2_;
  auVar4._12_2_ = auVar2._12_2_ + auVar1._12_2_;
  auVar4._14_2_ = auVar2._14_2_ + auVar1._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar4;
  auVar1 = vpaddusw_avx(auVar1,auVar2);
  auVar2 = vpcmpeqw_avx(auVar1,auVar4);
  auVar1._0_2_ = auVar3._0_2_ + auVar2._0_2_;
  auVar1._2_2_ = auVar3._2_2_ + auVar2._2_2_;
  auVar1._4_2_ = auVar3._4_2_ + auVar2._4_2_;
  auVar1._6_2_ = auVar3._6_2_ + auVar2._6_2_;
  auVar1._8_2_ = auVar3._8_2_ + auVar2._8_2_;
  auVar1._10_2_ = auVar3._10_2_ + auVar2._10_2_;
  auVar1._12_2_ = auVar3._12_2_ + auVar2._12_2_;
  auVar1._14_2_ = auVar3._14_2_ + auVar2._14_2_;
  auVar3 = vpcmpeqd_avx(auVar2,auVar2);
  auVar5 = vpsubw_avx(auVar1,auVar3);
  auVar2._0_2_ = auVar5._0_2_ + auVar6._0_2_;
  auVar2._2_2_ = auVar5._2_2_ + auVar6._2_2_;
  auVar2._4_2_ = auVar5._4_2_ + auVar6._4_2_;
  auVar2._6_2_ = auVar5._6_2_ + auVar6._6_2_;
  auVar2._8_2_ = auVar5._8_2_ + auVar6._8_2_;
  auVar2._10_2_ = auVar5._10_2_ + auVar6._10_2_;
  auVar2._12_2_ = auVar5._12_2_ + auVar6._12_2_;
  auVar2._14_2_ = auVar5._14_2_ + auVar6._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar2;
  auVar1 = vpaddusw_avx(auVar6,auVar5);
  auVar1 = vpcmpeqw_avx(auVar1,auVar2);
  auVar5 = vpsraw_avx(auVar5,0xf);
  auVar6._0_2_ = auVar5._0_2_ + *(short *)(param_1 + 0x46d0) + auVar1._0_2_;
  auVar6._2_2_ = auVar5._2_2_ + *(short *)(param_1 + 0x46d2) + auVar1._2_2_;
  auVar6._4_2_ = auVar5._4_2_ + *(short *)(param_1 + 0x46d4) + auVar1._4_2_;
  auVar6._6_2_ = auVar5._6_2_ + *(short *)(param_1 + 0x46d6) + auVar1._6_2_;
  auVar6._8_2_ = auVar5._8_2_ + *(short *)(param_1 + 0x46d8) + auVar1._8_2_;
  auVar6._10_2_ = auVar5._10_2_ + *(short *)(param_1 + 0x46da) + auVar1._10_2_;
  auVar6._12_2_ = auVar5._12_2_ + *(short *)(param_1 + 0x46dc) + auVar1._12_2_;
  auVar6._14_2_ = auVar5._14_2_ + *(short *)(param_1 + 0x46de) + auVar1._14_2_;
  auVar5 = vpsubw_avx(auVar6,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar5;
  auVar7 = vpsraw_avx(auVar5,0xf);
  auVar6 = vpsraw_avx(auVar2,0xf);
  auVar1 = vpcmpeqw_avx(auVar7,auVar5);
  auVar6 = vpcmpeqw_avx(auVar7,auVar6);
  auVar1 = vpand_avx(auVar1,auVar6);
  auVar6 = vpcmpgtw_avx(auVar5,auVar3);
  auVar1 = vpblendvb_avx(auVar6,auVar4,auVar1);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

