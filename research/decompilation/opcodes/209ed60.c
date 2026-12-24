
void FUN_0219ed60(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  
  auVar3 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar4 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar2 = vpmullw_avx(auVar4,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar2;
  auVar1 = vpmulhuw_avx(auVar4,auVar3);
  auVar3 = vpsraw_avx(auVar3,0xf);
  auVar4 = vpand_avx(auVar3,auVar4);
  auVar4 = vpsubw_avx(auVar1,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar4;
  auVar4 = vpsraw_avx(auVar4,0xf);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar4;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar2;
  return;
}

