
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219e960(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 in_ZMM4 [64];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar3 = vpmulhuw_avx(auVar4,*(undefined1 (*) [16])
                                (param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0)));
  auVar4 = *(undefined1 (*) [16])(param_1 + 0x46b0);
  auVar6 = *(undefined1 (*) [16])(param_1 + 0x46c0);
  auVar1._0_2_ = auVar4._0_2_ + auVar3._0_2_;
  auVar1._2_2_ = auVar4._2_2_ + auVar3._2_2_;
  auVar1._4_2_ = auVar4._4_2_ + auVar3._4_2_;
  auVar1._6_2_ = auVar4._6_2_ + auVar3._6_2_;
  auVar1._8_2_ = auVar4._8_2_ + auVar3._8_2_;
  auVar1._10_2_ = auVar4._10_2_ + auVar3._10_2_;
  auVar1._12_2_ = auVar4._12_2_ + auVar3._12_2_;
  auVar1._14_2_ = auVar4._14_2_ + auVar3._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  auVar4 = vpaddusw_avx(auVar4,auVar3);
  auVar2 = vpcmpeqw_avx(auVar4,auVar1);
  auVar3 = vpandn_avx(auVar2,_DAT_003266e0);
  auVar4._0_2_ = auVar6._0_2_ + auVar2._0_2_;
  auVar4._2_2_ = auVar6._2_2_ + auVar2._2_2_;
  auVar4._4_2_ = auVar6._4_2_ + auVar2._4_2_;
  auVar4._6_2_ = auVar6._6_2_ + auVar2._6_2_;
  auVar4._8_2_ = auVar6._8_2_ + auVar2._8_2_;
  auVar4._10_2_ = auVar6._10_2_ + auVar2._10_2_;
  auVar4._12_2_ = auVar6._12_2_ + auVar2._12_2_;
  auVar4._14_2_ = auVar6._14_2_ + auVar2._14_2_;
  auVar2 = vpcmpeqd_avx(in_ZMM4._0_16_,in_ZMM4._0_16_);
  auVar5 = vpsubw_avx(auVar4,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar5;
  auVar4 = vpaddusw_avx(auVar6,auVar3);
  auVar4 = vpcmpeqw_avx(auVar4,auVar5);
  auVar6._0_2_ = auVar4._0_2_ + *(short *)(param_1 + 0x46d0);
  auVar6._2_2_ = auVar4._2_2_ + *(short *)(param_1 + 0x46d2);
  auVar6._4_2_ = auVar4._4_2_ + *(short *)(param_1 + 0x46d4);
  auVar6._6_2_ = auVar4._6_2_ + *(short *)(param_1 + 0x46d6);
  auVar6._8_2_ = auVar4._8_2_ + *(short *)(param_1 + 0x46d8);
  auVar6._10_2_ = auVar4._10_2_ + *(short *)(param_1 + 0x46da);
  auVar6._12_2_ = auVar4._12_2_ + *(short *)(param_1 + 0x46dc);
  auVar6._14_2_ = auVar4._14_2_ + *(short *)(param_1 + 0x46de);
  auVar3 = vpsubw_avx(auVar6,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar3;
  auVar7 = vpsraw_avx(auVar3,0xf);
  auVar6 = vpsraw_avx(auVar5,0xf);
  auVar4 = vpcmpeqw_avx(auVar7,auVar3);
  auVar6 = vpcmpeqw_avx(auVar7,auVar6);
  auVar4 = vpand_avx(auVar4,auVar6);
  auVar6 = vpcmpgtw_avx(auVar3,auVar2);
  auVar4 = vpblendvb_avx(auVar6,auVar1,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar4;
  return;
}

