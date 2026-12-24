
void FUN_0219ddb0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  
  auVar2 = vpshufb_avx(*(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 7 & 0x1f0));
  auVar3 = vpsraw_avx(auVar1,0xf);
  auVar1 = vpcmpeqw_avx(auVar1,(undefined1  [16])0x0);
  auVar1 = vpandn_avx(auVar1,auVar2);
  auVar2 = vpsubw_avx(auVar1 ^ auVar3,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar2;
  auVar1 = vpsubsw_avx(auVar1 ^ auVar3,auVar3);
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

