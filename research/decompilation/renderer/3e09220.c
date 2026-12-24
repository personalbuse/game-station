
long * FUN_03f09220(long *param_1,undefined8 *param_2)

{
  ulong uVar1;
  code *pcVar2;
  undefined8 uVar3;
  long *plVar4;
  ulong uVar5;
  undefined8 uStack_308;
  undefined8 *puStack_300;
  undefined **ppuStack_2f8;
  undefined1 auStack_2f0 [8];
  char cStack_2e8;
  undefined *puStack_2e0;
  undefined *puStack_2d8;
  undefined *puStack_2d0;
  undefined4 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined1 *puStack_2b0;
  undefined8 auStack_2a8 [3];
  undefined *puStack_290;
  undefined1 *puStack_288;
  undefined8 uStack_280;
  undefined1 *puStack_278;
  undefined1 auStack_270 [256];
  undefined1 *puStack_170;
  ulong uStack_168;
  undefined1 uStack_160;
  undefined7 uStack_15f;
  undefined *puStack_150;
  undefined1 *puStack_148;
  undefined8 uStack_140;
  undefined1 *puStack_138;
  undefined1 auStack_130 [256];
  undefined **ppuStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  
  puStack_2b0 = (undefined1 *)&uStack_308;
  auStack_2a8[0] = *param_2;
  puStack_288 = auStack_270;
  uStack_280 = 0x100;
  puStack_290 = &UNK_04155d20;
  uStack_168 = 0;
  uStack_160 = 0;
  puStack_148 = auStack_130;
  uStack_140 = 0x100;
  puStack_150 = &UNK_04155d88;
  ppuStack_2f8 = &puStack_290;
  uStack_28 = 0xffffffffffffffff;
  uStack_20 = 0;
  uStack_308 = 0xa1;
  puStack_300 = auStack_2a8;
  auStack_2f0[0] = 0;
  cStack_2e8 = '\0';
  puStack_2d8 = &UNK_0039dd2f;
  puStack_2d0 = &UNK_0039dd47;
  uStack_2c8 = 0;
  uStack_2c0 = 0;
  uStack_2b8 = 0xffffffffffffffff;
  puStack_2e0 = &UNK_04155dc8;
  puStack_278 = puStack_288;
  puStack_170 = &uStack_160;
  puStack_138 = puStack_148;
  ppuStack_30 = ppuStack_2f8;
  func_0x03f10640(&puStack_2e0);
  if (cStack_2e8 == '\x01') {
    func_0x03fe0470(auStack_2f0);
  }
  uVar5 = (long)puStack_278 - (long)puStack_288;
  if (uVar5 == 0) goto LAB_03f09408;
  if ((uStack_168 ^ 0x7fffffffffffffff) < uVar5) {
    uVar3 = func_0x03fe0180(&UNK_003bf9cd);
    if (puStack_170 != &uStack_160) {
      func_0x03fe01a0(puStack_170,CONCAT71(uStack_15f,uStack_160) + 1);
    }
    func_0x03fdfb90(uVar3);
    pcVar2 = (code *)swi(3);
    plVar4 = (long *)(*pcVar2)();
    return plVar4;
  }
  uVar1 = uStack_168 + uVar5;
  if (puStack_170 == &uStack_160) {
    if (uVar1 < 0x10) goto LAB_03f093d8;
LAB_03f093bd:
    _ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_mutateEmmPKcm
              (&puStack_170,uStack_168,0);
  }
  else {
    if (CONCAT71(uStack_15f,uStack_160) < uVar1) goto LAB_03f093bd;
LAB_03f093d8:
    if (uVar5 == 1) {
      puStack_170[uStack_168] = *puStack_288;
    }
    else {
      func_0x03fdfba0(puStack_170 + uStack_168,puStack_288,uVar5);
    }
  }
  puStack_170[uVar1] = 0;
  uStack_168 = uVar1;
LAB_03f09408:
  uVar5 = uStack_168;
  *param_1 = (long)(param_1 + 2);
  if (puStack_170 == &uStack_160) {
    func_0x03fdfba0(param_1 + 2,&uStack_160,uStack_168 + 1);
  }
  else {
    *param_1 = (long)puStack_170;
    param_1[2] = CONCAT71(uStack_15f,uStack_160);
  }
  param_1[1] = uVar5;
  return param_1;
}

