
void FUN_0219ece0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  
  auVar1 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar2 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpmullw_avx(auVar2,auVar1);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar3;
  auVar3 = vpmulhuw_avx(auVar1,auVar2);
  auVar2 = vpsraw_avx(auVar2,0xf);
  auVar2 = vpand_avx(auVar2,auVar1);
  auVar2 = vpsubw_avx(auVar3,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar2;
  auVar3 = vpsraw_avx(auVar2,0xf);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar3;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar2;
  return;
}

