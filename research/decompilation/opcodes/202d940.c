
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0212d940(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined1 auVar2 [16];
  uint uVar3;
  undefined1 (*pauVar4) [16];
  long lVar5;
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auStack_18 [24];
  
  auVar2 = _DAT_003303c0;
  uVar3 = param_2 >> 0xb & 3;
  if (uVar3 - 2 < 2) {
    pauVar4 = (undefined1 (*) [16])auStack_18;
    lVar5 = 0x46a0;
  }
  else if (uVar3 == 0) {
    pauVar4 = (undefined1 (*) [16])(param_1 + 0x4670);
    lVar5 = 0x4660;
  }
  else {
    pauVar4 = (undefined1 (*) [16])(param_1 + 0x4690);
    lVar5 = 0x4680;
  }
  uVar1 = *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c));
  auVar6[0] = (undefined1)uVar1;
  auVar6[1] = auVar6[0];
  auVar6[2] = auVar6[0];
  auVar6[3] = auVar6[0];
  auVar6[4] = auVar6[0];
  auVar6[5] = auVar6[0];
  auVar6[6] = auVar6[0];
  auVar6[7] = auVar6[0];
  auVar6[8] = auVar6[0];
  auVar6[9] = auVar6[0];
  auVar6[10] = auVar6[0];
  auVar6[0xb] = auVar6[0];
  auVar6[0xc] = auVar6[0];
  auVar6[0xd] = auVar6[0];
  auVar6[0xe] = auVar6[0];
  auVar6[0xf] = auVar6[0];
  auVar6 = vpandn_avx(auVar6,_DAT_003303c0);
  auVar6 = vpcmpeqb_avx(auVar6,(undefined1  [16])0x0);
  *(undefined1 (*) [16])(param_1 + lVar5) = auVar6;
  auVar7[0] = (undefined1)((uint)uVar1 >> 8);
  auVar7[1] = auVar7[0];
  auVar7[2] = auVar7[0];
  auVar7[3] = auVar7[0];
  auVar7[4] = auVar7[0];
  auVar7[5] = auVar7[0];
  auVar7[6] = auVar7[0];
  auVar7[7] = auVar7[0];
  auVar7[8] = auVar7[0];
  auVar7[9] = auVar7[0];
  auVar7[10] = auVar7[0];
  auVar7[0xb] = auVar7[0];
  auVar7[0xc] = auVar7[0];
  auVar7[0xd] = auVar7[0];
  auVar7[0xe] = auVar7[0];
  auVar7[0xf] = auVar7[0];
  auVar2 = vpandn_avx(auVar7,auVar2);
  auVar2 = vpcmpeqb_avx(auVar2,(undefined1  [16])0x0);
  *pauVar4 = auVar2;
  return;
}

