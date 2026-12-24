
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219ede0(long param_1,uint param_2)

{
  short *psVar1;
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [32];
  undefined1 auVar7 [16];
  undefined1 auVar8 [32];
  undefined1 auVar9 [16];
  
  auVar5 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar2 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar4 = vpmullw_avx(auVar2,auVar5);
  auVar8 = vpmovzxwd_avx2(auVar2);
  auVar6 = vpmovzxwd_avx2(auVar5);
  auVar8 = vpmaddwd_avx2(auVar6,auVar8);
  auVar3._2_2_ = auVar4._2_2_ * 2;
  auVar3._0_2_ = auVar4._0_2_ * 2;
  auVar3._4_2_ = auVar4._4_2_ * 2;
  auVar3._6_2_ = auVar4._6_2_ * 2;
  auVar3._8_2_ = auVar4._8_2_ * 2;
  auVar3._10_2_ = auVar4._10_2_ * 2;
  auVar3._12_2_ = auVar4._12_2_ * 2;
  auVar3._14_2_ = auVar4._14_2_ * 2;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar3 ^ _DAT_0032de70;
  auVar7 = vpsrlw_avx(auVar4,0xf);
  auVar8 = vpsrld_avx2(auVar8,0xf);
  auVar8 = vpshufb_avx2(auVar8,_DAT_00342800);
  auVar9 = vpsrlw_avx(auVar3,0xf);
  auVar8 = vpermq_avx2(auVar8,0xe8);
  auVar3 = vpand_avx(auVar8._0_16_,_DAT_0032de80);
  auVar4._0_2_ = auVar9._0_2_ + auVar7._0_2_ + auVar3._0_2_;
  auVar4._2_2_ = auVar9._2_2_ + auVar7._2_2_ + auVar3._2_2_;
  auVar4._4_2_ = auVar9._4_2_ + auVar7._4_2_ + auVar3._4_2_;
  auVar4._6_2_ = auVar9._6_2_ + auVar7._6_2_ + auVar3._6_2_;
  auVar4._8_2_ = auVar9._8_2_ + auVar7._8_2_ + auVar3._8_2_;
  auVar4._10_2_ = auVar9._10_2_ + auVar7._10_2_ + auVar3._10_2_;
  auVar4._12_2_ = auVar9._12_2_ + auVar7._12_2_ + auVar3._12_2_;
  auVar4._14_2_ = auVar9._14_2_ + auVar7._14_2_ + auVar3._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar4;
  auVar7 = vpsraw_avx(auVar4,0xf);
  auVar3 = vpcmpeqw_avx(auVar2,auVar5);
  auVar2 = vpand_avx(auVar3,auVar7);
  auVar3 = vpandn_avx(auVar3,auVar7);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar3;
  psVar1 = (short *)(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0));
  *psVar1 = auVar4._0_2_ + auVar2._0_2_;
  psVar1[1] = auVar4._2_2_ + auVar2._2_2_;
  psVar1[2] = auVar4._4_2_ + auVar2._4_2_;
  psVar1[3] = auVar4._6_2_ + auVar2._6_2_;
  psVar1[4] = auVar4._8_2_ + auVar2._8_2_;
  psVar1[5] = auVar4._10_2_ + auVar2._10_2_;
  psVar1[6] = auVar4._12_2_ + auVar2._12_2_;
  psVar1[7] = auVar4._14_2_ + auVar2._14_2_;
  return;
}

