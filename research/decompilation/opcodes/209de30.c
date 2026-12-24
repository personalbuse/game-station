
void FUN_0219de30(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  
  auVar2 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3._0_2_ = auVar1._0_2_ + auVar2._0_2_;
  auVar3._2_2_ = auVar1._2_2_ + auVar2._2_2_;
  auVar3._4_2_ = auVar1._4_2_ + auVar2._4_2_;
  auVar3._6_2_ = auVar1._6_2_ + auVar2._6_2_;
  auVar3._8_2_ = auVar1._8_2_ + auVar2._8_2_;
  auVar3._10_2_ = auVar1._10_2_ + auVar2._10_2_;
  auVar3._12_2_ = auVar1._12_2_ + auVar2._12_2_;
  auVar3._14_2_ = auVar1._14_2_ + auVar2._14_2_;
  auVar3 = vpsubw_avx(auVar3,*(undefined1 (*) [16])(param_1 + 0x4660));
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar3;
  auVar3 = vpminsw_avx(auVar1,auVar2);
  auVar1 = vpmaxsw_avx(auVar1,auVar2);
  auVar3 = vpsubsw_avx(auVar3,*(undefined1 (*) [16])(param_1 + 0x4660));
  auVar1 = vpaddsw_avx(auVar3,auVar1);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  return;
}

