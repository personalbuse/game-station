
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219ef70(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [32];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [32];
  undefined1 auVar8 [16];
  
  auVar3 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar2 = vpmullw_avx(auVar1,auVar3);
  auVar7 = vpmovzxwd_avx2(auVar1);
  auVar4 = vpmovzxwd_avx2(auVar3);
  auVar7 = vpmaddwd_avx2(auVar4,auVar7);
  auVar6._2_2_ = auVar2._2_2_ * 2;
  auVar6._0_2_ = auVar2._0_2_ * 2;
  auVar6._4_2_ = auVar2._4_2_ * 2;
  auVar6._6_2_ = auVar2._6_2_ * 2;
  auVar6._8_2_ = auVar2._8_2_ * 2;
  auVar6._10_2_ = auVar2._10_2_ * 2;
  auVar6._12_2_ = auVar2._12_2_ * 2;
  auVar6._14_2_ = auVar2._14_2_ * 2;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar6 ^ _DAT_0032de70;
  auVar5 = vpsrlw_avx(auVar2,0xf);
  auVar7 = vpsrld_avx2(auVar7,0xf);
  auVar7 = vpshufb_avx2(auVar7,_DAT_00342800);
  auVar8 = vpsrlw_avx(auVar6,0xf);
  auVar7 = vpermq_avx2(auVar7,0xe8);
  auVar6 = vpand_avx(auVar7._0_16_,_DAT_0032de80);
  auVar2._0_2_ = auVar8._0_2_ + auVar5._0_2_ + auVar6._0_2_;
  auVar2._2_2_ = auVar8._2_2_ + auVar5._2_2_ + auVar6._2_2_;
  auVar2._4_2_ = auVar8._4_2_ + auVar5._4_2_ + auVar6._4_2_;
  auVar2._6_2_ = auVar8._6_2_ + auVar5._6_2_ + auVar6._6_2_;
  auVar2._8_2_ = auVar8._8_2_ + auVar5._8_2_ + auVar6._8_2_;
  auVar2._10_2_ = auVar8._10_2_ + auVar5._10_2_ + auVar6._10_2_;
  auVar2._12_2_ = auVar8._12_2_ + auVar5._12_2_ + auVar6._12_2_;
  auVar2._14_2_ = auVar8._14_2_ + auVar5._14_2_ + auVar6._14_2_;
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar2;
  auVar6 = vpsraw_avx(auVar2,0xf);
  auVar1 = vpcmpeqw_avx(auVar1,auVar3);
  auVar1 = vpandn_avx(auVar1,auVar6);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar1;
  auVar6 = vpor_avx(auVar6,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1 ^ auVar6;
  return;
}

