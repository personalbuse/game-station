
void FUN_0219db70(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  
  auVar5 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpcmpeqw_avx(auVar1,auVar5);
  auVar4 = vpcmpgtw_avx(auVar1,auVar5);
  auVar2 = vpand_avx(*(undefined1 (*) [16])(param_1 + 0x4660),
                     *(undefined1 (*) [16])(param_1 + 0x4670));
  auVar2 = vpandn_avx(auVar2,auVar3);
  auVar2 = vpor_avx(auVar2,auVar4);
  *(undefined1 (*) [16])(param_1 + 0x4680) = auVar2;
  auVar1 = vpblendvb_avx(auVar5,auVar1,auVar2);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 (*) [16])(param_1 + 0x4690) = (undefined1  [16])0x0;
  *(undefined8 *)(param_1 + 0x4660) = 0;
  *(undefined8 *)(param_1 + 0x4668) = 0;
  *(undefined8 *)(param_1 + 0x4670) = 0;
  *(undefined8 *)(param_1 + 0x4678) = 0;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

