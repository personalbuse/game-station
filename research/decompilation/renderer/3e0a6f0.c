
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0a6f0(void)

{
  int **ppiVar1;
  long lVar2;
  code *pcVar3;
  float fVar4;
  float fVar5;
  undefined8 *puVar6;
  int *piVar7;
  long lVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  int *piVar14;
  ulong uVar15;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  int iVar16;
  uint uVar17;
  ulong uVar18;
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 in_register_000015c4 [12];
  int *piStack_490;
  int *piStack_488;
  int *piStack_480;
  undefined1 auStack_478 [8];
  float fStack_470;
  float fStack_46c;
  undefined1 auStack_468 [8];
  float fStack_460;
  float fStack_45c;
  int *piStack_450;
  undefined1 auStack_448 [16];
  undefined1 auStack_438 [16];
  undefined1 auStack_428 [12];
  undefined4 uStack_41c;
  undefined4 uStack_418;
  undefined1 uStack_414;
  undefined4 uStack_410;
  undefined1 uStack_40c;
  byte bStack_40b;
  byte bStack_40a;
  undefined2 uStack_409;
  undefined4 uStack_407;
  undefined4 uStack_400;
  undefined1 uStack_3fc;
  int *piStack_3f8;
  undefined4 uStack_3ec;
  undefined1 auStack_3e8 [32];
  undefined1 auStack_3c8 [32];
  undefined1 auStack_3a8 [32];
  undefined1 auStack_388 [32];
  undefined1 auStack_368 [32];
  undefined1 auStack_348 [32];
  undefined1 auStack_328 [32];
  undefined1 auStack_308 [32];
  undefined1 auStack_2e8 [32];
  undefined1 auStack_2c8 [16];
  undefined1 auStack_2b8 [16];
  undefined4 uStack_2a8;
  undefined4 uStack_2a4;
  undefined8 uStack_2a0;
  undefined1 auStack_298 [32];
  undefined1 auStack_278 [32];
  undefined1 auStack_258 [32];
  undefined1 auStack_238 [32];
  undefined1 auStack_218 [32];
  undefined1 auStack_1f8 [32];
  undefined1 auStack_1d8 [32];
  undefined1 auStack_1b8 [32];
  undefined1 auStack_198 [32];
  undefined1 auStack_178 [20];
  undefined1 auStack_164 [12];
  undefined1 auStack_158 [20];
  undefined1 auStack_140 [272];
  
  lVar2 = *(long *)(_DAT_041924c0 + 0x48);
  uStack_410 = 0;
  auStack_428 = ZEXT812(0);
  uStack_418 = 0;
  uStack_414 = 0;
  uStack_409 = 0x101;
  uStack_407 = 0x1010101;
  uStack_400 = 0;
  uStack_3fc = 0;
  uStack_40c = 1;
  bStack_40b = DAT_041924b4 ^ 1;
  bStack_40a = DAT_041924b4;
  if (bStack_40b == 0) {
    if (_DAT_041924b0 == 2) {
      uStack_410 = 1;
    }
    else if (_DAT_041924b0 == 8) {
      uStack_410 = 3;
    }
    else if (_DAT_041924b0 == 4) {
      uStack_410 = 2;
    }
  }
  if ((DAT_041924b9 == '\x01') && (DAT_041924a9 != '\0')) {
    uStack_414 = 1;
    uStack_418 = 0x1e;
    if (DAT_041924a8 != '\0') {
      uStack_418 = 0x24;
    }
  }
  uStack_41c = uStack_418;
  func_0x03f95370(&piStack_450,_DAT_041924c8,auStack_428,5);
  lVar8 = _DAT_041d2528;
  uVar13 = _DAT_041d2520;
  auStack_2c8._0_12_ = ZEXT812(0);
  auStack_2c8._12_4_ = 0;
  auStack_158 = ZEXT420(0);
  auStack_178._16_4_ = 0;
  auStack_178._0_16_ = auStack_2c8;
  auStack_164 = (undefined1  [12])0x0;
  auStack_1f8 = ZEXT1632(auStack_2c8);
  auStack_2e8 = ZEXT1632(auStack_2c8);
  uStack_2a4 = 0;
  uStack_2a0 = 0;
  auStack_2b8 = (undefined1  [16])0x0;
  auStack_3e8 = ZEXT1632(auStack_2c8);
  uStack_2a8 = 1;
  uStack_3ec = 1;
  if (DAT_041924b5 == '\x01') {
    uStack_2a4 = 0x20;
  }
  auStack_3c8 = auStack_3e8;
  auStack_3a8 = auStack_3e8;
  auStack_388 = auStack_3e8;
  auStack_368 = auStack_3e8;
  auStack_348 = auStack_3e8;
  auStack_328 = auStack_3e8;
  auStack_308 = auStack_3e8;
  auStack_298 = auStack_2e8;
  auStack_278 = auStack_2e8;
  auStack_258 = auStack_2e8;
  auStack_238 = auStack_2e8;
  auStack_218 = auStack_2e8;
  auStack_1d8 = auStack_1f8;
  auStack_1b8 = auStack_1f8;
  auStack_198 = auStack_1f8;
  if (_DAT_041d2528 == 0) {
    uVar13 = 0;
  }
  else {
    uVar12 = func_0x03f2a6f0(lVar2,&UNK_01290a80,0x47c,auStack_298);
    uVar13 = func_0x03f2a6f0(lVar2,uVar13,lVar8,&uStack_3ec);
    uVar13 = func_0x03f2b5a0(lVar2,uVar12,uVar13,0);
  }
  uVar9 = func_0x03f8f060();
  iVar10 = func_0x03fdfd90(lVar2 + 0x3158);
  if (iVar10 != 0) {
    uVar13 = func_0x03fe02b0(iVar10);
    uVar13 = func_0x03f0e460(uVar13);
    uVar13 = func_0x03f0e460(uVar13);
    uVar13 = func_0x03f0e460(uVar13);
    uVar13 = func_0x03f0e460(uVar13);
    uVar13 = func_0x03f0e460(uVar13);
    uVar13 = func_0x03f0e460(uVar13);
    func_0x03f08bd0(&piStack_480);
    func_0x03f0f190(&piStack_488);
    func_0x03f0f190(&piStack_490);
    func_0x03f08bd0(&piStack_450);
    func_0x03fdfb90(uVar13);
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  func_0x03f36f40(&piStack_490,lVar2,uVar9,0,0);
  func_0x03fdfda0(lVar2 + 0x3158);
  func_0x03f47dd0(auStack_140,lVar2,0);
  func_0x03f77640(piStack_490,auStack_140,0);
  func_0x03f7d6a0(piStack_490,uVar13);
  piStack_490[0xcaa] = 6;
  piStack_490[0xcab] = -1;
  piStack_490[0xca8] = 0x180;
  piStack_490[0xca9] = 0;
  *(byte *)(piStack_490 + 0xc99) = *(byte *)(piStack_490 + 0xc99) | 1;
  uVar13 = *(undefined8 *)(piStack_490 + 0xc93);
  if (piStack_450 == (int *)0x0) {
    _fStack_460 = 0;
    auStack_468 = (undefined1  [8])*(ulong *)(piStack_490 + 0xc8f);
    register0x00001208 = 0;
    auStack_478 = *(ulong *)(piStack_490 + 0xc91);
    uVar9 = extraout_var;
  }
  else {
    uVar15 = 1;
    if (DAT_041924b4 == 0) {
      uVar15 = (ulong)_DAT_041924b0;
    }
    uVar15 = (piStack_450[0x1c] + (uint)(piStack_450[0x1c] == 0)) / uVar15;
    iVar10 = (int)uVar15;
    if (DAT_041924a9 == '\x01') {
      uVar18 = (ulong)(uint)(iVar10 << 4) * 0x38e38e39;
    }
    else {
      uVar18 = (ulong)(uint)(iVar10 * 4) * 0xaaaaaaab;
    }
    func_0x03a35b60(_DAT_04192460,&piStack_488,&piStack_480);
    uVar17 = (uint)(uVar18 >> 0x21);
    if (DAT_041924ac == '\x01') {
      iVar16 = (int)(((ulong)piStack_488 & 0xffffffff) / (uVar18 >> 0x21));
      iVar11 = (int)(((ulong)piStack_480 & 0xffffffff) / uVar15);
      if (iVar16 < iVar11) {
        iVar11 = iVar16;
      }
      iVar16 = 1;
      if (1 < iVar11) {
        iVar16 = iVar11;
      }
      auStack_478._0_4_ = (undefined4)(iVar10 * iVar16);
      register0x00001304 = in_register_000015c4;
      auStack_438._0_4_ = (undefined4)(int)(iVar16 * uVar17);
      auStack_438._4_12_ = in_register_000015c4;
      auVar33 = vcvtdq2ps_avx(ZEXT416((uint)piStack_488));
      auVar19 = vinsertps_avx(auStack_438,_auStack_478,0x10);
      auVar33 = vsubps_avx(auVar33,auVar19);
      auVar19._0_4_ = (int)(auVar33._0_4_ * _DAT_00335748);
      auVar19._4_4_ = (int)(auVar33._4_4_ * _DAT_00335748);
      auVar19._8_4_ = (int)(auVar33._8_4_ * _DAT_00335748);
      auVar19._12_4_ = (int)(auVar33._12_4_ * _DAT_00335748);
      _auStack_468 = vcvtdq2ps_avx(auVar19);
    }
    else {
      auVar20._0_4_ = (float)uVar17;
      auVar20._4_12_ = in_register_000015c4;
      auVar26._0_4_ = (float)uVar15;
      auVar26._4_12_ = in_register_000015c4;
      auVar33 = vcvtdq2ps_avx(ZEXT416((uint)piStack_488));
      auVar19 = vinsertps_avx(auVar20,auVar26,0x10);
      auVar19 = vdivps_avx(auVar33,auVar19);
      auVar27 = vmovshdup_avx(auVar19);
      auVar19 = vminss_avx(auVar19,auVar27);
      fVar4 = auVar19._0_4_ * auVar26._0_4_;
      _auStack_478 = ZEXT416((uint)fVar4);
      fVar5 = auVar19._0_4_ * auVar20._0_4_;
      auStack_438 = ZEXT416((uint)fVar5);
      auVar19 = vinsertps_avx(ZEXT416((uint)fVar5),ZEXT416((uint)fVar4),0x10);
      auVar33 = vsubps_avx(auVar33,auVar19);
      auStack_468._0_4_ = auVar33._0_4_ * _DAT_00335748;
      auStack_468._4_4_ = auVar33._4_4_ * _DAT_00335748;
      fStack_460 = auVar33._8_4_ * _DAT_00335748;
      fStack_45c = auVar33._12_4_ * _DAT_00335748;
    }
    if (DAT_041924b5 == '\x01') {
      auVar33 = vinsertps_avx(auStack_438,_auStack_478,0x10);
      auVar27._4_4_ = _DAT_00333290;
      auVar27._0_4_ = _DAT_00333290;
      auVar27._8_4_ = _DAT_00333290;
      auVar27._12_4_ = _DAT_00333290;
      auVar19 = vdivps_avx(auVar27,auVar33);
      auVar40._4_4_ = _DAT_00337320;
      auVar40._0_4_ = _DAT_00337320;
      auVar40._8_4_ = _DAT_00337320;
      auVar40._12_4_ = _DAT_00337320;
      auVar33._8_8_ = 0;
      auVar33._0_8_ = *(ulong *)(piStack_450 + 0x1b);
      auVar33 = vpmaxud_avx(auVar33,auVar40);
      auVar33 = vpmovzxdq_avx(auVar33);
      auVar41._8_8_ = _DAT_003f1450;
      auVar41._0_8_ = _DAT_003f1450;
      auVar33 = vpor_avx(auVar33,auVar41);
      auVar33 = vsubpd_avx(auVar33,auVar41);
      auVar33 = vcvtpd2ps_avx(auVar33);
      auVar27 = vdivps_avx(auVar27,auVar33);
      auVar33 = vmovlhps_avx(auVar33,auVar27);
      *(undefined1 (*) [16])(piStack_490 + 0xc36) = auVar33;
      piStack_490[0xc3a] = auStack_438._0_4_;
      piStack_490[0xc3b] = auStack_478._0_4_;
      uVar12 = vmovlps_avx(auVar19);
      *(undefined8 *)(piStack_490 + 0xc3c) = uVar12;
      *(byte *)(piStack_490 + 0xc99) = *(byte *)(piStack_490 + 0xc99) | 0x80;
    }
    func_0x03f7e100(piStack_490,0,0,*(undefined8 *)(piStack_450 + 10),0);
    uVar12 = vmovlps_avx(_auStack_468);
    *(undefined8 *)(piStack_490 + 0xc8f) = uVar12;
    piStack_490[0xc91] = auStack_438._0_4_;
    piStack_490[0xc92] = auStack_478._0_4_;
    *(undefined8 *)(piStack_490 + 0xc93) = uVar13;
    *(byte *)(piStack_490 + 0xc99) = *(byte *)(piStack_490 + 0xc99) | 4;
    func_0x03f7e210(piStack_490,3,1,0,0);
    _auStack_478 = vinsertps_avx(auStack_438,ZEXT416((uint)auStack_478._0_4_),0x10);
    uVar9 = extraout_var_00;
  }
  piVar14 = piStack_490;
  puVar6 = _DAT_04192350;
  if (_DAT_04192370 == _DAT_04192350) {
    if (_DAT_041923b0 == (int *)0x0) {
      auVar33 = vmovshdup_avx(_auStack_478);
      auStack_438 = vmovshdup_avx(_auStack_468);
      if ((_DAT_041923a8 != (int *)0x0) && (DAT_041924ba != '\0')) {
        piStack_488 = piStack_490;
        if (piStack_490 != (int *)0x0) {
          LOCK();
          *piStack_490 = *piStack_490 + 1;
          UNLOCK();
        }
        piVar7 = _DAT_041923a8;
        piStack_480 = _DAT_041923a8;
        LOCK();
        *_DAT_041923a8 = *_DAT_041923a8 + 1;
        UNLOCK();
        auStack_448 = auVar33;
        func_0x03f7e100(piStack_490,0,0,*(undefined8 *)(piVar7 + 10),0);
        auVar25._0_4_ = (float)auStack_478._0_4_ + (float)auStack_468._0_4_;
        auVar25._4_4_ = (float)auStack_478._4_4_ + (float)auStack_468._4_4_;
        auVar25._8_4_ = fStack_470 + fStack_460;
        auVar25._12_4_ = fStack_46c + fStack_45c;
        auVar38._4_4_ = _DAT_00337320;
        auVar38._0_4_ = _DAT_00337320;
        auVar38._8_4_ = _DAT_00337320;
        auVar38._12_4_ = _DAT_00337320;
        auVar32._8_8_ = 0;
        auVar32._0_8_ = *(ulong *)(piVar7 + 0x1b);
        auVar33 = vpmaxud_avx(auVar32,auVar38);
        auVar33 = vpmovzxdq_avx(auVar33);
        auVar39._8_8_ = _DAT_003f1450;
        auVar39._0_8_ = _DAT_003f1450;
        auVar33 = vpor_avx(auVar33,auVar39);
        auVar33 = vsubpd_avx(auVar33,auVar39);
        auVar33 = vcvtpd2ps_avx(auVar33);
        auVar19 = vsubps_avx(auVar25,auVar33);
        auVar33 = vmovlhps_avx(auVar19,auVar33);
        *(undefined1 (*) [16])(piVar14 + 0xc8f) = auVar33;
        *(undefined8 *)(piVar14 + 0xc93) = uVar13;
        *(byte *)(piVar14 + 0xc99) = *(byte *)(piVar14 + 0xc99) | 4;
        func_0x03f7e210(piVar14,3,1,0,0);
        LOCK();
        *piVar7 = *piVar7 + -1;
        UNLOCK();
        if (*piVar7 == 0) {
          func_0x03f64ee0(*(long *)(piVar7 + 6) + 0x1720,piVar7);
        }
        auVar33 = auStack_448;
        if (piStack_488 != (int *)0x0) {
          LOCK();
          *piStack_488 = *piStack_488 + -1;
          UNLOCK();
          if (*piStack_488 == 0) {
            func_0x03f7efb0(*(long *)(piStack_488 + 2) + 0x1a38);
            auVar33 = auStack_448;
          }
        }
      }
    }
    else {
      piStack_488 = piStack_490;
      if (piStack_490 != (int *)0x0) {
        LOCK();
        *piStack_490 = *piStack_490 + 1;
        UNLOCK();
      }
      piVar7 = _DAT_041923b0;
      piStack_480 = _DAT_041923b0;
      LOCK();
      *_DAT_041923b0 = *_DAT_041923b0 + 1;
      UNLOCK();
      func_0x03f7e100(piStack_490,0,0,*(undefined8 *)(piVar7 + 10),0);
      auVar24._0_4_ = (float)auStack_478._0_4_ + (float)auStack_468._0_4_;
      auVar24._4_4_ = (float)auStack_478._4_4_ + (float)auStack_468._4_4_;
      auVar24._8_4_ = fStack_470 + fStack_460;
      auVar24._12_4_ = fStack_46c + fStack_45c;
      auVar36._4_4_ = _DAT_00337320;
      auVar36._0_4_ = _DAT_00337320;
      auVar36._8_4_ = _DAT_00337320;
      auVar36._12_4_ = _DAT_00337320;
      auVar31._8_8_ = 0;
      auVar31._0_8_ = *(ulong *)(piVar7 + 0x1b);
      auVar33 = vpmaxud_avx(auVar31,auVar36);
      auVar33 = vpmovzxdq_avx(auVar33);
      auVar37._8_8_ = _DAT_003f1450;
      auVar37._0_8_ = _DAT_003f1450;
      auVar33 = vpor_avx(auVar33,auVar37);
      auVar33 = vsubpd_avx(auVar33,auVar37);
      auVar33 = vcvtpd2ps_avx(auVar33);
      auVar19 = vsubps_avx(auVar24,auVar33);
      auVar33 = vmovlhps_avx(auVar19,auVar33);
      *(undefined1 (*) [16])(piVar14 + 0xc8f) = auVar33;
      *(undefined8 *)(piVar14 + 0xc93) = uVar13;
      *(byte *)(piVar14 + 0xc99) = *(byte *)(piVar14 + 0xc99) | 4;
      func_0x03f7e210(piVar14,3,1,0,0);
      LOCK();
      *piVar7 = *piVar7 + -1;
      UNLOCK();
      if (*piVar7 == 0) {
        func_0x03f64ee0(*(long *)(piVar7 + 6) + 0x1720,piVar7);
      }
      auVar33 = vmovshdup_avx(_auStack_478);
      auStack_438 = vmovshdup_avx(_auStack_468);
      if (piStack_488 != (int *)0x0) {
        LOCK();
        *piStack_488 = *piStack_488 + -1;
        UNLOCK();
        if (*piStack_488 == 0) {
          auStack_448 = auVar33;
          func_0x03f7efb0(*(long *)(piStack_488 + 2) + 0x1a38);
          auVar33 = auStack_448;
        }
      }
    }
  }
  else {
    ppiVar1 = (int **)(_DAT_04192350 + 5);
    piVar14 = (int *)_DAT_04192350[5];
    if (piVar14 == (int *)0x0) {
      func_0x03f0dc60(&piStack_488,lVar2,CONCAT44(uVar9,(int)(float)auStack_478._0_4_),_DAT_04192458
                      ,*_DAT_04192350);
      if (ppiVar1 == &piStack_488) {
        if (piStack_488 != (int *)0x0) {
          LOCK();
          *piStack_488 = *piStack_488 + -1;
          UNLOCK();
          if (*piStack_488 == 0) {
            func_0x03f64ee0(*(long *)(piStack_488 + 6) + 0x1720);
          }
        }
      }
      else {
        piVar14 = *ppiVar1;
        if (piVar14 != (int *)0x0) {
          LOCK();
          *piVar14 = *piVar14 + -1;
          UNLOCK();
          if (*piVar14 == 0) {
            func_0x03f64ee0(*(long *)(piVar14 + 6) + 0x1720);
          }
        }
        *ppiVar1 = piStack_488;
      }
      func_0x03a359a8(*(undefined4 *)(puVar6 + 4),&UNK_03f0f170,0);
      piVar14 = *ppiVar1;
    }
    func_0x03f7e100(piStack_490,0,0,*(undefined8 *)(piVar14 + 10),0);
    auVar28._4_4_ = _DAT_00337320;
    auVar28._0_4_ = _DAT_00337320;
    auVar28._8_4_ = _DAT_00337320;
    auVar28._12_4_ = _DAT_00337320;
    auVar21._8_8_ = 0;
    auVar21._0_8_ = *(ulong *)(*ppiVar1 + 0x1b);
    auVar33 = vpmaxud_avx(auVar21,auVar28);
    auVar33 = vpmovzxdq_avx(auVar33);
    auVar29._8_8_ = _DAT_003f1450;
    auVar29._0_8_ = _DAT_003f1450;
    auVar33 = vpor_avx(auVar33,auVar29);
    auVar33 = vsubpd_avx(auVar33,auVar29);
    auVar33 = vcvtpd2ps_avx(auVar33);
    auVar22._0_4_ = (float)auStack_478._0_4_ + auStack_468._0_4_;
    auVar22._4_4_ = (float)auStack_478._4_4_ + auStack_468._4_4_;
    auVar22._8_4_ = fStack_470 + auStack_468._8_4_;
    auVar22._12_4_ = fStack_46c + auStack_468._12_4_;
    auVar19 = ZEXT416((uint)(auStack_468._0_4_ +
                            ((float)auStack_478._0_4_ - auVar33._0_4_) * _DAT_00335748));
    _auStack_468 = vroundss_avx(auVar19,auVar19,9);
    auVar19 = vsubps_avx(auVar22,auVar33);
    auStack_438 = vmovshdup_avx(auVar19);
    piStack_490[0xc8f] = auStack_468._0_4_;
    piStack_490[0xc90] = auStack_438._0_4_;
    uVar12 = vmovlpd_avx(auVar33);
    *(undefined8 *)(piStack_490 + 0xc91) = uVar12;
    *(undefined8 *)(piStack_490 + 0xc93) = uVar13;
    *(byte *)(piStack_490 + 0xc99) = *(byte *)(piStack_490 + 0xc99) | 4;
    _auStack_478 = auVar33;
    func_0x03f7e210(piStack_490,3,1,0,0);
    auVar33 = vmovshdup_avx(_auStack_478);
  }
  piVar14 = piStack_490;
  if ((_DAT_041923e8 != 0 & _DAT_04192370 == _DAT_04192350 & DAT_041924b8) == 1) {
    piStack_3f8 = piStack_490;
    if (piStack_490 != (int *)0x0) {
      LOCK();
      *piStack_490 = *piStack_490 + 1;
      UNLOCK();
    }
    auStack_448 = auVar33;
    func_0x03f7e100(piStack_490,0,0,*(undefined8 *)(_DAT_041923e8 + 0x28),0);
    lVar8 = _DAT_041923e8;
    piVar14[0xc8f] = auStack_468._0_4_;
    auVar34._4_4_ = _DAT_00337320;
    auVar34._0_4_ = _DAT_00337320;
    auVar34._8_4_ = _DAT_00337320;
    auVar34._12_4_ = _DAT_00337320;
    auVar30._8_8_ = 0;
    auVar30._0_8_ = *(ulong *)(lVar8 + 0x6c);
    auVar33 = vpmaxud_avx(auVar30,auVar34);
    auVar33 = vpmovzxdq_avx(auVar33);
    auVar35._8_8_ = _DAT_003f1450;
    auVar35._0_8_ = _DAT_003f1450;
    auVar33 = vpor_avx(auVar33,auVar35);
    auVar33 = vsubpd_avx(auVar33,auVar35);
    auVar33 = vcvtpd2ps_avx(auVar33);
    auVar19 = vmovshdup_avx(auVar33);
    piVar14[0xc90] = (int)(((float)auStack_448._0_4_ + (float)auStack_438._0_4_) - auVar19._0_4_);
    uVar12 = vmovlpd_avx(auVar33);
    *(undefined8 *)(piVar14 + 0xc91) = uVar12;
    *(undefined8 *)(piVar14 + 0xc93) = uVar13;
    *(byte *)(piVar14 + 0xc99) = *(byte *)(piVar14 + 0xc99) | 4;
    func_0x03f7e210(piVar14,3,1,0,0);
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) {
      func_0x03f7efb0(*(long *)(piVar14 + 2) + 0x1a38,piVar14);
    }
  }
  piVar14 = piStack_490;
  (**(code **)(*(long *)(piStack_490 + 4) + 0xe0))(*(undefined8 *)(piStack_490 + 6));
  piVar14[0xca6] = 0;
  piVar14[0xca7] = 0;
  auVar23._0_12_ = ZEXT812(0);
  auVar23._12_4_ = 0;
  *(undefined1 (*) [16])(piVar14 + 10) = auVar23;
  *(undefined1 *)(piVar14 + 0xca0) = 1;
  func_0x03f774a0(piVar14);
  func_0x03f2a580(lVar2,&piStack_490,0,0,0);
  if (piStack_490 != (int *)0x0) {
    LOCK();
    *piStack_490 = *piStack_490 + -1;
    UNLOCK();
    if (*piStack_490 == 0) {
      func_0x03f7efb0(*(long *)(piStack_490 + 2) + 0x1a38);
    }
  }
  if (piStack_450 != (int *)0x0) {
    LOCK();
    *piStack_450 = *piStack_450 + -1;
    UNLOCK();
    if (*piStack_450 == 0) {
      func_0x03f64ee0(*(long *)(piStack_450 + 6) + 0x1720);
    }
  }
  return;
}

