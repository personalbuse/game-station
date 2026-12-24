
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01ebb0b0(long param_1,uint param_2,uint param_3,uint param_4)

{
  undefined1 auVar1 [16];
  uint uVar2;
  long lVar3;
  uint uVar4;
  uint uVar5;
  code *pcVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  ulong uVar6;
  
  uVar5 = param_2 >> 2 & 0x3fff;
  uVar6 = (ulong)uVar5;
  switch(uVar6) {
  case 2:
    uVar4 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x4b5d8);
    *(uint *)(param_1 + 0x4b5d8) = uVar4;
    uVar5 = *(uint *)(param_1 + 0x4b5d4);
    if ((uVar5 & 0xffffe000) == 0x1ffe0000) {
      pcVar7 = (code *)&UNK_0209a510;
    }
    else if (uVar5 + 0xf0000000 < 0xfc00000) {
      pcVar7 = (code *)&UNK_01f54780;
    }
    else {
      pcVar7 = (code *)&UNK_01ebb3c0;
      if ((uVar5 & 0xf8000000) == 0x8000000) {
        pcVar7 = (code *)&UNK_01ec0530;
      }
    }
    uVar4 = (uint)((uVar4 & 1) == 0 && 0x7d < (uVar4 & 0xffffff)) + (uVar4 & 0xffffff) + 1;
    uVar8 = *(uint *)(param_1 + 0x4b5d0) & 0xfffffe;
    (*(code *)PTR_DAT_0415f520)(uVar8,uVar4,0);
    lVar3 = (*pcVar7)(param_1,uVar5 & 0xfffffffe,uVar8,uVar4);
    *(long *)(param_1 + 0x49a18) = lVar3 + *(long *)(param_1 + 0x4a920);
    *(undefined1 *)(param_1 + 0x49a20) = 1;
    func_0x01ec0150(param_1);
    iVar9 = uVar4 + (int)*(undefined8 *)(param_1 + 0x4b5d0);
    iVar10 = uVar4 + (int)((ulong)*(undefined8 *)(param_1 + 0x4b5d0) >> 0x20);
    goto code_r0x01ebb37d;
  case 3:
    uVar4 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x4b5dc);
    *(uint *)(param_1 + 0x4b5dc) = uVar4;
    uVar5 = *(uint *)(param_1 + 0x4b5d4);
    if ((uVar5 & 0xffffe000) == 0x1ffe0000) {
      pcVar7 = (code *)&UNK_0209a8c0;
    }
    else if (uVar5 + 0xf0000000 < 0xfc00000) {
      pcVar7 = (code *)&UNK_01f54af0;
    }
    else {
      pcVar7 = (code *)&UNK_01ebb500;
      if ((uVar5 & 0xf8000000) == 0x8000000) {
        pcVar7 = (code *)&UNK_01ec12e0;
      }
    }
    uVar8 = (uint)((uVar4 & 1) == 0 && 0x7d < (uVar4 & 0xffffff)) + (uVar4 & 0xffffff) + 1;
    uVar4 = uVar8;
    if (uVar8 < 0x81) {
      uVar2 = *(uint *)(param_1 + 0x4b5d0) & 6;
      uVar4 = uVar8 - uVar2;
      if (uVar8 < uVar2) {
        uVar4 = 0;
      }
    }
    uVar8 = *(uint *)(param_1 + 0x4b5d0) & 0xfffffe;
    (*(code *)PTR_DAT_0415f520)(uVar8,uVar4,1);
    lVar3 = (*pcVar7)(param_1,uVar5 & 0xfffffffe,uVar8,uVar4);
    *(long *)(param_1 + 0x49a18) = lVar3 + *(long *)(param_1 + 0x4a920);
    *(undefined1 *)(param_1 + 0x49a20) = 1;
    func_0x01ec0150(param_1);
    iVar9 = uVar4 + (int)*(undefined8 *)(param_1 + 0x4b5d0);
    iVar10 = uVar4 + (int)((ulong)*(undefined8 *)(param_1 + 0x4b5d0) >> 0x20);
code_r0x01ebb37d:
    auVar1._0_4_ = iVar9 + _UNK_0032d0d0;
    auVar1._4_4_ = iVar10 + _UNK_0032d0d4;
    auVar1._8_4_ = uVar4 + _UNK_0032d0d8;
    auVar1._12_4_ = uVar4 + _UNK_0032d0dc;
    auVar1 = vpand_avx(auVar1,_UNK_00326d60);
    *(long *)(param_1 + 0x4b5d0) = auVar1._0_8_;
    *(byte *)(param_1 + 0x4b5e0) = *(byte *)(param_1 + 0x4b5e0) | 1;
    return;
  case 4:
    if ((param_4 & param_3 & 2) != 0) {
      *(byte *)(param_1 + 0x4b5e0) = *(byte *)(param_1 + 0x4b5e0) & 0xf7;
      uVar5 = *(uint *)(param_1 + 0x4af38) & 0xffffffef;
      *(uint *)(param_1 + 0x4af38) = uVar5;
      if ((*(uint *)(param_1 + 0x4af3c) & uVar5) == 0) {
        *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
      }
    }
    if ((param_4 & param_3 & 1) == 0) {
      return;
    }
    *(undefined4 *)(param_1 + 0x4b5e0) = 0;
    return;
  case 5:
  case 6:
  case 9:
  case 10:
    *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4) =
         param_3 & param_4 & 0xff | ~param_4 & *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4);
    return;
  case 7:
  case 0xb:
    uVar5 = ~param_4 & *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4);
    param_3 = param_3 & param_4 & 0xf;
    break;
  case 8:
  case 0xc:
    uVar5 = ~param_4 & *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4);
    param_3 = param_3 & param_4 & 3;
    break;
  default:
    if (0xd < uVar5) {
      (*(code *)PTR_DAT_0415a238)(uVar6,0xe,&UNK_04005e70);
      pcVar7 = (code *)swi(3);
      (*pcVar7)();
      return;
    }
    uVar5 = ~param_4 & *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4);
    param_3 = param_3 & param_4;
  }
  *(uint *)(param_1 + 0x4b5d0 + uVar6 * 4) = param_3 | uVar5;
  return;
}

