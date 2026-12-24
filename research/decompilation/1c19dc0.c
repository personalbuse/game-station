
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01d19dc0(undefined8 param_1,undefined8 param_2,double param_3,long param_4,long param_5,
                 ulong param_6)

{
  char cVar1;
  undefined8 uVar2;
  code *pcVar3;
  double dVar4;
  undefined1 auVar5 [16];
  char cVar6;
  uint uVar7;
  uint uVar8;
  undefined2 *puVar9;
  undefined *puVar10;
  ulong uVar11;
  ulong uVar12;
  undefined1 *puVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  ulong uVar17;
  ulong uVar18;
  undefined *puVar19;
  ulong uVar20;
  undefined1 auVar22 [16];
  double dVar21;
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  double extraout_XMM1_Qa;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  double dStack_60;
  double dStack_58;
  double *pdStack_50;
  undefined *puStack_48;
  double *pdStack_40;
  undefined *puStack_38;
  
  if (*(long *)(param_4 + 0x4b260) == 0) {
    return;
  }
  if ((*(long *)(param_4 + 0xd30) != -1) && (*(char *)(param_4 + 0x1014) != '\0')) {
    return;
  }
  auVar28._8_8_ = 0;
  auVar28._0_8_ = *(ulong *)(param_4 + 0x4af88);
  auVar32._8_8_ = 0;
  auVar32._0_8_ = *(ulong *)(param_4 + 0x48db0);
  param_6 = param_6 >> 1;
  uVar12 = *(ulong *)(param_4 + 0x4b240);
  uVar18 = param_6 - uVar12;
  auVar31._0_8_ = param_3;
  if (param_6 < uVar12 || uVar18 == 0) {
    *(ulong *)(param_4 + 0x4b240) = param_6;
    if (param_6 != 0) {
      lVar16 = *(long *)(param_4 + 0x4b238);
      uVar12 = param_6;
      goto LAB_01d19ec9;
    }
    uVar12 = 0;
  }
  else {
    if (*(long *)(param_4 + 0x4b230) - uVar12 < uVar18) {
      func_0x02004500(param_4 + 0x4b230,uVar12,uVar18,2,2);
      lVar16 = *(long *)(param_4 + 0x4b238);
      puVar9 = (undefined2 *)(lVar16 + *(ulong *)(param_4 + 0x4b240) * 2);
      uVar11 = *(ulong *)(param_4 + 0x4b240);
      auVar31._0_8_ = param_3;
    }
    else {
      lVar16 = *(long *)(param_4 + 0x4b238);
      puVar9 = (undefined2 *)(lVar16 + uVar12 * 2);
      uVar11 = uVar12;
    }
    if (1 < uVar18) {
      (*(code *)PTR_memset_0415a700)(puVar9,0,(~uVar12 + param_6) * 2);
      puVar9 = (undefined2 *)(lVar16 + (uVar11 + param_6) * 2 + uVar12 * -2 + -2);
      uVar11 = (uVar11 + uVar18) - 1;
    }
    *puVar9 = 0;
    *(ulong *)(param_4 + 0x4b240) = uVar11 + 1;
    uVar12 = uVar11 + 1;
LAB_01d19ec9:
    uVar18 = *(ulong *)(param_4 + 0xa70);
    lVar14 = *(long *)(param_4 + 0xa68) + param_5;
    uVar11 = 0;
    lVar15 = 0;
    do {
      if (uVar12 <= uVar11) {
LAB_01d1a31f:
        (*(code *)PTR_DAT_0415a238)(uVar11,uVar12,&UNK_03ffc878);
        dStack_58 = extraout_XMM1_Qa;
        goto LAB_01d1a332;
      }
      puVar10 = (undefined *)(lVar14 + 3 + lVar15);
      if (uVar18 <= param_5 + lVar15 + 3U) {
        puVar10 = &UNK_003698f0;
      }
      puVar19 = (undefined *)(lVar14 + 2 + lVar15);
      if (uVar18 <= param_5 + lVar15 + 2U) {
        puVar19 = &UNK_003698f0;
      }
      *(ushort *)(lVar16 + lVar15) = CONCAT11(*puVar10,*puVar19);
      if (uVar12 <= uVar11 + 1) {
        uVar11 = (*(code *)PTR_DAT_0415a238)(uVar11 + 1,uVar12,&UNK_03ffc890);
        goto LAB_01d1a31f;
      }
      puVar10 = (undefined *)(lVar14 + 1 + lVar15);
      if (uVar18 <= param_5 + lVar15 + 1U) {
        puVar10 = &UNK_003698f0;
      }
      puVar19 = (undefined *)(lVar14 + lVar15);
      if (uVar18 <= (ulong)(param_5 + lVar15)) {
        puVar19 = &UNK_003698f0;
      }
      *(ushort *)(lVar16 + 2 + lVar15) = CONCAT11(*puVar10,*puVar19);
      uVar11 = uVar11 + 2;
      lVar15 = lVar15 + 4;
    } while (uVar11 < param_6);
  }
  auVar22._8_8_ = 0;
  auVar22._0_8_ = _DAT_00328290;
  auVar28 = vunpcklps_avx(auVar28,auVar22);
  auVar26 = vsubpd_avx(auVar28,_DAT_00326090);
  auVar28 = vshufpd_avx(auVar26,auVar26,1);
  auVar31 = vunpcklps_avx(auVar32,auVar22);
  auVar22 = vsubpd_avx(auVar31,_DAT_00326090);
  auVar32 = vshufpd_avx(auVar22,auVar22,1);
  auVar30._8_8_ = 0;
  auVar30._0_8_ = *(ulong *)(param_4 + 0x48770);
  auVar5._8_8_ = _UNK_00328298;
  auVar5._0_8_ = _DAT_00328290;
  auVar31 = vunpcklps_avx(auVar30,auVar5);
  auVar5 = vsubpd_avx(auVar31,_DAT_00326090);
  auVar31 = vshufpd_avx(auVar5,auVar5,1);
  auVar31._0_8_ = (auVar31._0_8_ + auVar5._0_8_) * _DAT_003f1028;
  dVar21 = ((auVar28._0_8_ + auVar26._0_8_) / (auVar32._0_8_ + auVar22._0_8_)) * auVar31._0_8_;
  if ((dVar21 <= 0.0) || (uVar12 == 0)) {
    return;
  }
  uVar18 = uVar12 * 2;
  dVar4 = dVar21 + dVar21;
  uVar11 = (long)(dVar4 - _DAT_003f1dc8) & (long)dVar4 >> 0x3f | (long)dVar4;
  if (dVar4 < 0.0) {
    uVar11 = 0;
  }
  uVar20 = 0xffffffffffffffff;
  if (dVar4 <= _DAT_003f0da8) {
    uVar20 = uVar11;
  }
  cVar1 = *(char *)(param_4 + 0x4b450);
  uVar20 = uVar20 & 0xfffffffffffffffc;
  uVar12 = uVar20 + uVar12 * -2;
  if (uVar20 < uVar18) {
    uVar12 = 0;
  }
  uVar11 = *(ulong *)(param_4 + 0x4b258);
  uVar17 = uVar12 - uVar11;
  if (uVar11 <= uVar12 && uVar17 != 0) {
    if (*(long *)(param_4 + 0x4b248) - uVar11 < uVar17) {
      func_0x02004500(param_4 + 0x4b248,uVar11,uVar17,1,1);
      uVar11 = *(ulong *)(param_4 + 0x4b258);
      lVar16 = *(long *)(param_4 + 0x4b250);
      puVar13 = (undefined1 *)(uVar11 + lVar16);
    }
    else {
      lVar16 = *(long *)(param_4 + 0x4b250);
      puVar13 = (undefined1 *)(uVar11 + lVar16);
    }
    if (1 < uVar17) {
      (*(code *)PTR_memset_0415a700)(puVar13,0,uVar17 - 1);
      uVar11 = (uVar11 + uVar17) - 1;
      puVar13 = (undefined1 *)(lVar16 + uVar11);
    }
    *puVar13 = 0;
    *(ulong *)(param_4 + 0x4b258) = uVar11 + 1;
  }
  uVar2 = *(undefined8 *)(param_4 + 0x4b260);
  cVar6 = (*(code *)PTR_DAT_0415d550)(uVar2);
  if (cVar6 == '\0') {
    return;
  }
  uVar7 = (*(code *)PTR_DAT_0415d558)(uVar2);
  uVar8 = (*(code *)PTR_DAT_0415d560)(uVar2);
  if ((int)(uVar8 | uVar7) < 0) goto LAB_01d1a245;
  dVar21 = (double)(int)uVar7 / dVar21;
  if (dVar21 <= _DAT_003f33d0) {
    if (uVar8 == 0) {
      if (uVar18 < uVar20) {
        (*(code *)PTR_DAT_0415d570)(uVar2,*(undefined8 *)(param_4 + 0x4b250),uVar12 & 0xffffffff);
      }
      dVar21 = 0.0;
    }
    if (cVar1 != '\0') goto LAB_01d1a191;
    auVar26._8_8_ = 0;
    auVar26._0_8_ = _DAT_003f1c28;
  }
  else {
    (*(code *)PTR_DAT_0415d568)(uVar2);
    dVar21 = _DAT_003f11e8;
    if (cVar1 == '\0') {
      auVar26._8_8_ = 0;
      auVar26._0_8_ = _DAT_003f1c28;
    }
    else {
LAB_01d1a191:
      dStack_58 = ((double)(long)uVar18 / auVar31._0_8_) * _DAT_003f33d8;
      auVar31._0_8_ = (double)((ulong)dStack_58 ^ _DAT_00330320);
      auVar31._8_8_ = _UNK_00330328;
      if (dStack_58 < auVar31._0_8_) {
LAB_01d1a332:
        pdStack_50 = &dStack_60;
        puStack_48 = PTR_DAT_0415c390;
        pdStack_40 = &dStack_58;
        puStack_38 = PTR_DAT_0415c390;
        dStack_60 = auVar31._0_8_;
        (*(code *)PTR_DAT_0415a6f0)(&UNK_0037f9aa,&pdStack_50,&UNK_03ffc5b8);
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      auVar33._8_8_ = 0;
      auVar33._0_8_ = _DAT_003f33e0;
      auVar23._8_8_ = 0;
      auVar23._0_8_ = (dVar21 + _DAT_003f1c68) * _DAT_003f3110 + _DAT_003f1c28;
      auVar28 = vmaxsd_avx(auVar33,auVar23);
      auVar34._8_8_ = 0;
      auVar34._0_8_ = _DAT_003f2420;
      auVar28 = vminsd_avx(auVar34,auVar28);
      auVar24._8_8_ = 0;
      auVar24._0_8_ = auVar28._0_8_ - *(double *)(param_4 + 0x4b268);
      auVar28 = vmaxsd_avx(auVar31,auVar24);
      auVar29._8_8_ = 0;
      auVar29._0_8_ = dStack_58;
      auVar28 = vminsd_avx(auVar29,auVar28);
      auVar25._8_8_ = 0;
      auVar25._0_8_ = *(double *)(param_4 + 0x4b268) + auVar28._0_8_;
      auVar28 = vmaxsd_avx(auVar33,auVar25);
      auVar26 = vminsd_avx(auVar34,auVar28);
    }
  }
  *(double *)(param_4 + 0x4b268) = auVar26._0_8_;
  auVar27._0_4_ = (float)auVar26._0_8_;
  auVar27._4_12_ = auVar26._4_12_;
  (*(code *)PTR_DAT_0415d578)(auVar27._0_8_,uVar2);
  (*(code *)PTR_DAT_0415d570)(uVar2,*(undefined8 *)(param_4 + 0x4b238),uVar18 & 0xffffffff);
LAB_01d1a245:
  (*(code *)PTR_DAT_0415d580)(uVar2);
  return;
}

