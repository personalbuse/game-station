
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219d840(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  
  auVar4 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar8 = vpsraw_avx(auVar1 ^ auVar4,0xf);
  *(undefined1 (*) [16])(param_1 + 0x4660) = auVar8;
  auVar5 = vpsubw_avx(auVar8 ^ auVar4,auVar8);
  auVar6 = vpsubw_avx(auVar1,auVar5);
  auVar2 = vpcmpeqw_avx(auVar1,auVar5);
  auVar7 = vpsraw_avx(auVar4,0xf);
  auVar4 = vpcmpgtw_avx(auVar6,(undefined1  [16])0x0);
  auVar9._4_4_ = _DAT_00333ea0;
  auVar9._0_4_ = _DAT_00333ea0;
  auVar9._8_4_ = _DAT_00333ea0;
  auVar9._12_4_ = _DAT_00333ea0;
  auVar9 = vpcmpgtw_avx(auVar9,auVar6);
  auVar3 = vpor_avx(auVar2,auVar4);
  auVar4 = vpblendvb_avx(auVar3,auVar7,auVar8);
  *(undefined1 (*) [16])(param_1 + 0x4690) = auVar4;
  auVar4 = vpblendvb_avx(auVar7,auVar9,auVar8);
  *(undefined1 (*) [16])(param_1 + 0x4680) = auVar4;
  auVar4 = vpcmpeqw_avx(auVar6,auVar8);
  auVar4 = vpand_avx(auVar4,auVar8);
  *(undefined1 (*) [16])(param_1 + 0x46a0) = auVar4;
  auVar4 = vpcmpeqw_avx(auVar4,(undefined1  [16])0x0);
  auVar4 = vpandn_avx(auVar2,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x4670) = auVar4;
  auVar4 = vpblendvb_avx(auVar3,auVar9,auVar8);
  auVar1 = vpblendvb_avx(auVar1,auVar5,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

