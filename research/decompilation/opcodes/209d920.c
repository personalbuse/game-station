
void FUN_0219d920(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  
  auVar5 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar2 = *(undefined1 (*) [16])(param_1 + 0x4660);
  auVar6 = vpsubw_avx(auVar2 ^ auVar5,auVar2);
  auVar7 = vpsubw_avx(auVar1,auVar6);
  auVar3 = vpaddusw_avx(auVar1,auVar5);
  auVar7 = vpcmpeqw_avx(auVar3,auVar7);
  auVar3 = vpcmpeqw_avx((undefined1  [16])0x0,*(undefined1 (*) [16])(param_1 + 0x46a0));
  auVar4 = vpcmpeqw_avx(auVar1,auVar6);
  auVar3 = vpand_avx(auVar3,auVar4);
  auVar3 = vpand_avx(auVar3,auVar7);
  auVar7 = vpor_avx(auVar4,auVar7);
  auVar7 = vpand_avx(*(undefined1 (*) [16])(param_1 + 0x46a0),auVar7);
  auVar4 = vpor_avx(auVar3,auVar7);
  auVar3 = vpminuw_avx(auVar5,auVar1);
  auVar7 = vpcmpeqw_avx(auVar5,auVar3);
  auVar3 = vpandn_avx(*(undefined1 (*) [16])(param_1 + 0x4670),auVar2);
  auVar3 = vpblendvb_avx(*(undefined1 (*) [16])(param_1 + 0x4680),auVar4,auVar3);
  auVar4 = vpor_avx(*(undefined1 (*) [16])(param_1 + 0x4670),auVar2);
  auVar7 = vpblendvb_avx(auVar7,*(undefined1 (*) [16])(param_1 + 0x4690),auVar4);
  auVar2 = vpblendvb_avx(auVar7,auVar3,auVar2);
  auVar1 = vpblendvb_avx(auVar1,auVar6,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x4690) = auVar7;
  *(undefined1 (*) [16])(param_1 + 0x4680) = auVar3;
  *(undefined1 (*) [16])(param_1 + 0x46a0) = (undefined1  [16])0x0;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

