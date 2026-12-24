
void FUN_0219f8e0(long param_1,uint param_2)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  undefined1 auVar9 [16];
  
  auVar9 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  psVar1 = (short *)(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  sVar2 = psVar1[1];
  sVar3 = psVar1[2];
  sVar4 = psVar1[3];
  sVar5 = psVar1[4];
  sVar6 = psVar1[5];
  sVar7 = psVar1[6];
  sVar8 = psVar1[7];
  *(short *)(param_1 + 0x46b0) = auVar9._0_2_ + *psVar1;
  *(short *)(param_1 + 0x46b2) = auVar9._2_2_ + sVar2;
  *(short *)(param_1 + 0x46b4) = auVar9._4_2_ + sVar3;
  *(short *)(param_1 + 0x46b6) = auVar9._6_2_ + sVar4;
  *(short *)(param_1 + 0x46b8) = auVar9._8_2_ + sVar5;
  *(short *)(param_1 + 0x46ba) = auVar9._10_2_ + sVar6;
  *(short *)(param_1 + 0x46bc) = auVar9._12_2_ + sVar7;
  *(short *)(param_1 + 0x46be) = auVar9._14_2_ + sVar8;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = (undefined1  [16])0x0;
  return;
}

