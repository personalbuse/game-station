
void FUN_0219da20(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 in_ZMM5 [64];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar5 = vpsraw_avx(auVar1 ^ auVar4,0xf);
  auVar2 = vpand_avx(auVar1,auVar5);
  auVar3._0_2_ = auVar2._0_2_ + auVar4._0_2_;
  auVar3._2_2_ = auVar2._2_2_ + auVar4._2_2_;
  auVar3._4_2_ = auVar2._4_2_ + auVar4._4_2_;
  auVar3._6_2_ = auVar2._6_2_ + auVar4._6_2_;
  auVar3._8_2_ = auVar2._8_2_ + auVar4._8_2_;
  auVar3._10_2_ = auVar2._10_2_ + auVar4._10_2_;
  auVar3._12_2_ = auVar2._12_2_ + auVar4._12_2_;
  auVar3._14_2_ = auVar2._14_2_ + auVar4._14_2_;
  auVar6 = vpsraw_avx(auVar3,0xf);
  *(undefined1 (*) [16])(param_1 + 0x4680) = auVar6;
  auVar3 = vpor_avx(auVar1,auVar5);
  auVar2 = vpcmpgtw_avx(auVar4,auVar3);
  auVar3 = vpcmpeqd_avx(in_ZMM5._0_16_,in_ZMM5._0_16_);
  *(undefined1 (*) [16])(param_1 + 0x4690) = auVar2 ^ auVar3;
  auVar3 = vpblendvb_avx(auVar2 ^ auVar3,auVar6,auVar5);
  auVar1 = vpblendvb_avx(auVar1,auVar5 ^ auVar4,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x46a0) = (undefined1  [16])0x0;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  return;
}

