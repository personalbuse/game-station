
void FUN_0219f850(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 in_ZMM3 [64];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar2 = vpcmpeqw_avx(auVar1,auVar4);
  auVar3 = vpcmpeqd_avx(in_ZMM3._0_16_,in_ZMM3._0_16_);
  *(undefined1 (*) [16])(param_1 + 0x4670) = auVar2 ^ auVar3;
  auVar2 = vpmaxuw_avx(auVar1,auVar4);
  auVar2 = vpcmpeqw_avx(auVar1,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x4660) = auVar2 ^ auVar3;
  auVar1 = vpsubw_avx(auVar1,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

