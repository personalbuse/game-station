
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219eeb0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [32];
  undefined1 auVar3 [32];
  undefined1 auVar4 [32];
  
  auVar1 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar2 = vpmovzxwd_avx2(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0)));
  auVar4 = vpmovzxwd_avx2(auVar1);
  auVar4 = vpmaddwd_avx2(auVar4,auVar2);
  auVar2 = vpcmpgtd_avx2(SUB6432(ZEXT1664((undefined1  [16])0x0),0),auVar4);
  auVar3 = vpsrld_avx2(auVar2,0x1b);
  auVar2._0_4_ = auVar4._0_4_ + auVar3._0_4_;
  auVar2._4_4_ = auVar4._4_4_ + auVar3._4_4_;
  auVar2._8_4_ = auVar4._8_4_ + auVar3._8_4_;
  auVar2._12_4_ = auVar4._12_4_ + auVar3._12_4_;
  auVar2._16_4_ = auVar4._16_4_ + auVar3._16_4_;
  auVar2._20_4_ = auVar4._20_4_ + auVar3._20_4_;
  auVar2._24_4_ = auVar4._24_4_ + auVar3._24_4_;
  auVar2._28_4_ = auVar4._28_4_ + auVar3._28_4_;
  auVar4 = vpsrld_avx2(auVar2,0x10);
  auVar1 = vpackusdw_avx(auVar4._0_16_,auVar4._16_16_);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar1;
  auVar4 = vpshufb_avx2(auVar2,_DAT_00342800);
  auVar4 = vpermq_avx2(auVar4,0xe8);
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar4._0_16_;
  *(undefined1 (*) [16])(param_1 + 0x46b0) = (undefined1  [16])0x0;
  auVar2 = vpsrad_avx2(auVar2,1);
  auVar1 = vpackssdw_avx(auVar2._0_16_,auVar2._16_16_);
  auVar1 = vpand_avx(auVar1,_DAT_00330a30);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

