
void FUN_0219e2c0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  
  auVar2 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpsubw_avx(auVar2,*(undefined1 (*) [16])(param_1 + 0x4660));
  auVar4 = vpsubw_avx(auVar1,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar4;
  auVar4 = vpsubsw_avx(auVar2,*(undefined1 (*) [16])(param_1 + 0x4660));
  auVar2 = vpcmpgtw_avx(auVar4,auVar3);
  auVar1 = vpsubsw_avx(auVar1,auVar4);
  auVar1 = vpaddsw_avx(auVar1,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  return;
}

