
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
FUN_03f09810(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
            undefined1 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
            ulong param_9,undefined8 param_10,undefined8 param_11,undefined8 param_12,
            undefined8 param_13,undefined8 param_14,undefined8 param_15)

{
  undefined1 auVar1 [16];
  undefined *puVar2;
  int *piVar3;
  undefined1 auVar4 [16];
  uint uVar5;
  char cVar6;
  int iVar7;
  long lVar8;
  undefined8 *puVar9;
  undefined8 uVar10;
  long *plVar11;
  code *pcVar12;
  undefined4 uVar13;
  float fVar14;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined1 auStack_d8 [16];
  undefined1 auStack_c8 [8];
  long lStack_c0;
  undefined1 auStack_b8 [32];
  undefined1 auStack_98 [32];
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined1 auStack_68 [16];
  undefined1 auStack_58 [32];
  
  func_0x03fdfbd0(0x41924d0,0,0x40050);
  _DAT_04192440 = ZEXT812(0);
  _DAT_0419244c = 0;
  _DAT_04192460 = param_1;
  func_0x03a35cd8(param_1);
  cVar6 = func_0x03a359a0(&UNK_03f08c80,0);
  if (cVar6 == '\0') {
    cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_0035eed3);
    puVar2 = PTR_stderr_0416b350;
    if (cVar6 == '\0') {
      func_0x03fe02c0(&UNK_003eb27a,0x24,1,*(undefined8 *)PTR_stderr_0416b350);
      func_0x03fe0200(*(undefined8 *)puVar2);
    }
    if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
      func_0x03f0e940(&DAT_041d2540);
      func_0x03fe0250(&DAT_041d2548);
    }
    if (DAT_041d2540 != '\x01') {
      return 0;
    }
    pcVar12 = (code *)swi(3);
    uVar10 = (*pcVar12)();
    return uVar10;
  }
  _DAT_041924b0 = param_15;
  uVar10 = _DAT_041924b0;
  _DAT_04192490 = param_11;
  uRam0000000004192498 = param_12;
  uRam00000000041924a0 = param_13;
  _uRam00000000041924a8 = param_14;
  _DAT_04192470 = param_7;
  uRam0000000004192478 = param_8;
  _DAT_04192480 = param_9;
  uRam0000000004192488 = param_10;
  _DAT_041d2520 = &UNK_01290770;
  DAT_041924b5 = (char)((ulong)param_15 >> 0x28);
  if (DAT_041924b5 != '\0') {
    _DAT_041d2520 = &UNK_0128eb20;
  }
  _DAT_041d2528 = 500;
  if (DAT_041924b5 != '\0') {
    _DAT_041d2528 = 0x1c44;
  }
  _DAT_041924b0 = uVar10;
  lVar8 = func_0x03fe0150(0xee8);
  func_0x03f19ca0(lVar8);
  _DAT_041924c0 = lVar8;
  puVar9 = (undefined8 *)func_0x03fe0150(0x50);
  *puVar9 = &UNK_04155e50;
  puVar9[1] = 0;
  *(undefined1 *)(puVar9 + 2) = 0;
  puVar9[7] = 0;
  _auStack_c8 = ZEXT812(0);
  register0x0000120c = 0;
  iVar7 = func_0x03fdfcf0(1,auStack_c8);
  if (iVar7 < 0) {
    lVar8 = 0;
  }
  else {
    lVar8 = (long)auStack_c8 * 1000000000 + lStack_c0;
  }
  puVar9[3] = lVar8;
  puVar9[4] = lVar8;
  puVar9[5] = 0;
  *puVar9 = &UNK_041566e0;
  *(undefined1 *)(puVar9 + 9) = 0;
  _DAT_04192450 = puVar9;
  puVar9[8] = _DAT_04192460;
  lVar8 = _DAT_041924c0;
  *(undefined8 **)(_DAT_041924c0 + 0x878) = puVar9;
  func_0x03f24ac0(lVar8,(uint)DAT_041924ab * 2 + 1);
  func_0x03f24c60(_DAT_041924c0,0);
  auStack_58 = ZEXT1232(ZEXT812(0));
  uVar10 = func_0x03a35d20();
  cVar6 = func_0x03f56480(uVar10,0);
  lVar8 = _DAT_041924c0;
  if (cVar6 == '\0') {
    cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_003d5a8a);
    puVar2 = PTR_stderr_0416b350;
    if (cVar6 == '\0') {
      func_0x03fe02c0(&UNK_003ca947,0x27,1,*(undefined8 *)PTR_stderr_0416b350);
      func_0x03fe0200(*(undefined8 *)puVar2);
    }
    if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
      func_0x03f0e940(&DAT_041d2540);
      func_0x03fe0250(&DAT_041d2548);
    }
    if (DAT_041d2540 == '\x01') {
      pcVar12 = (code *)swi(3);
      uVar10 = (*pcVar12)();
      return uVar10;
    }
    goto LAB_03f09af5;
  }
  cVar6 = func_0x03f1e240(_DAT_041924c0,1,auStack_58,0,0);
  if (cVar6 != '\0') {
    func_0x03f1a4f0(lVar8);
    cVar6 = func_0x03f1a590(lVar8);
    if (cVar6 != '\0') {
      if (_DAT_041924b0 == 2) {
        uVar13 = 0x47;
      }
      else if (_DAT_041924b0 == 8) {
        uVar13 = 0x53;
      }
      else if (_DAT_041924b0 == 4) {
        uVar13 = 0x4b;
      }
      else {
        _DAT_041924b0 = CONCAT44(DAT_041924b0_4,1);
        uVar13 = 3;
      }
      plVar11 = (long *)func_0x03fe0150(0x58210);
      func_0x03f90b90(plVar11,*(undefined8 *)(_DAT_041924c0 + 0x48),_DAT_04192470,0,
                      _DAT_04192480 & 0xffffffff,_DAT_04192480 >> 1,uVar13);
      _DAT_041924c8 = plVar11;
      _DAT_041d2530 =
           func_0x03f692a0(*plVar11 + 0x1b70,plVar11[3] + 0x28,2,0,
                           *(undefined8 *)(plVar11[3] + 0x68));
      if (_DAT_041d2530 == 0) {
        cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_0037ecfb);
        puVar2 = PTR_stderr_0416b350;
        if (cVar6 == '\0') {
          func_0x03fe02c0(&UNK_003d06ab,0x1c,1,*(undefined8 *)PTR_stderr_0416b350);
          func_0x03fe0200(*(undefined8 *)puVar2);
        }
        if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
          func_0x03f0e940(&DAT_041d2540);
          func_0x03fe0250(&DAT_041d2548);
        }
        if (DAT_041d2540 == '\x01') {
          pcVar12 = (code *)swi(3);
          uVar10 = (*pcVar12)();
          return uVar10;
        }
      }
      _DAT_041d2538 =
           func_0x03f692a0(*_DAT_041924c8 + 0x1b70,_DAT_041924c8[2] + 0x28,2,0,
                           *(undefined8 *)(_DAT_041924c8[2] + 0x68));
      if (_DAT_041d2538 == 0) {
        cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_003c577d);
        puVar2 = PTR_stderr_0416b350;
        if (cVar6 == '\0') {
          func_0x03fe02c0(&UNK_0037ed0f,0x24,1,*(undefined8 *)PTR_stderr_0416b350);
          func_0x03fe0200(*(undefined8 *)puVar2);
        }
        if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
          func_0x03f0e940(&DAT_041d2540);
          func_0x03fe0250(&DAT_041d2548);
        }
        if (DAT_041d2540 == '\x01') {
          pcVar12 = (code *)swi(3);
          uVar10 = (*pcVar12)();
          return uVar10;
        }
      }
      plVar11 = _DAT_041924c8;
      uStack_e0 = 0;
      puStack_e8 = &UNK_03f0ea10;
      auStack_d8._8_8_ = &UNK_03f0ebd0;
      auStack_d8._0_8_ = &UNK_03f0ebe0;
      cVar6 = *(char *)((long)_DAT_041924c8 + 0x581f1);
      pcVar12 = (code *)&UNK_03f0ebe0;
      if (cVar6 == '\0') {
LAB_03f09d63:
        (*pcVar12)(&puStack_e8,&puStack_e8,3);
        if (cVar6 != '\0') goto LAB_03f09d78;
        cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_003f04e9);
        puVar2 = PTR_stderr_0416b350;
        if (cVar6 == '\0') {
          func_0x03fe02c0(&UNK_003ba224,0x48,1,*(undefined8 *)PTR_stderr_0416b350);
          func_0x03fe0200(*(undefined8 *)puVar2);
        }
        if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
          func_0x03f0e940(&DAT_041d2540);
          func_0x03fe0250(&DAT_041d2548);
        }
        if (DAT_041d2540 == '\x01') {
          pcVar12 = (code *)swi(3);
          uVar10 = (*pcVar12)();
          return uVar10;
        }
        DAT_041d2550 = 0;
LAB_03f09dd4:
        _DAT_04192338 = 0;
      }
      else {
        puStack_78 = &UNK_03f0ea10;
        uStack_70 = 0;
        auStack_d8._0_12_ = ZEXT812(0);
        auStack_d8._12_4_ = 0;
        _auStack_c8 = *(undefined1 (*) [16])(_DAT_041924c8 + 0x22);
        _DAT_041924c8[0x22] = (long)&UNK_03f0ea10;
        plVar11[0x23] = 0;
        auVar1 = *(undefined1 (*) [16])(plVar11 + 0x24);
        pcVar12 = (code *)plVar11[0x24];
        plVar11[0x24] = (long)&UNK_03f0ebe0;
        auStack_b8._0_16_ = auVar1;
        plVar11[0x25] = (long)&UNK_03f0ebd0;
        auStack_68 = auStack_d8;
        if (pcVar12 != (code *)0x0) {
          (*pcVar12)(auStack_c8,auStack_c8,3);
          if ((code *)auStack_68._0_8_ != (code *)0x0) {
            (*(code *)auStack_68._0_8_)(&puStack_78,&puStack_78,3);
          }
        }
        pcVar12 = (code *)auStack_d8._0_8_;
        if ((code *)auStack_d8._0_8_ != (code *)0x0) goto LAB_03f09d63;
LAB_03f09d78:
        DAT_041d2550 = *(byte *)((long)_DAT_041924c8 + 0x581f3) ^ 1;
        _DAT_04192338 = 7;
        if (DAT_041d2550 == 0) goto LAB_03f09dd4;
      }
      uVar5 = _DAT_04192480;
      auStack_c8._0_4_ = 0;
      func_0x03f0ec10(&DAT_041922d8,_DAT_04192480 >> (char)_DAT_04192338 + 3,auStack_c8);
      auStack_c8._0_4_ = 0;
      func_0x03f0ec10(&DAT_041922f0,uVar5 >> 3,auStack_c8);
      lVar8 = _DAT_041922f8 - _DAT_041922f0 >> 2;
      if (_DAT_04192338 == 0) {
        lVar8 = 0;
      }
      auStack_c8._0_4_ = 0;
      func_0x03f0ec10(0x4192308,lVar8,auStack_c8);
      lVar8 = _DAT_041922e0 - _DAT_041922d8 >> 2;
      if (_DAT_04192338 == 0) {
        lVar8 = 0;
      }
      auVar1._12_4_ = 0;
      auVar1._0_12_ = stack0xffffffffffffff3c;
      _auStack_c8 = auVar1 << 0x20;
      func_0x03f0ec10(0x4192320,lVar8,auStack_c8);
      plVar11 = _DAT_041924c8;
      _DAT_0419233c = 0;
      if ((DAT_041d2550 == 1) && (*(char *)((long)_DAT_041924c8 + 0x581f1) == '\x01')) {
        _DAT_041924c8[0x26] = (long)&UNK_03f0f010;
      }
      _DAT_041d2558 = ZEXT812(0);
      register0x0000120c = 0;
      _DAT_041d2568 = 0;
      _DAT_041d2580 = 0;
      _DAT_041d2598 = 0;
      _DAT_041d2570 = _DAT_041d2558;
      _DAT_041d2588 = _DAT_041d2558;
      if (*(char *)((long)plVar11 + 0x581f2) == '\0') {
        cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_00398dcc);
        puVar2 = PTR_stderr_0416b350;
        if (cVar6 == '\0') {
          func_0x03fe02c0(&UNK_0037ecca,0x30,1,*(undefined8 *)PTR_stderr_0416b350);
          func_0x03fe0200(*(undefined8 *)puVar2);
        }
        if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
          func_0x03f0e940(&DAT_041d2540);
          func_0x03fe0250(&DAT_041d2548);
        }
        if (DAT_041d2540 == '\x01') {
          pcVar12 = (code *)swi(3);
          uVar10 = (*pcVar12)();
          return uVar10;
        }
      }
      else {
        uVar10 = func_0x03a35b80(param_2,param_3);
        fVar14 = (float)func_0x03a35b48(_DAT_04192460);
        _DAT_04192458 = func_0x039a8750(fVar14 * _DAT_00334ad8,uVar10,1);
        uVar10 = func_0x03a35b80(param_2,param_3);
        fVar14 = (float)func_0x03a35b48(_DAT_04192460);
        _DAT_04192468 = func_0x039a8750(fVar14 * _DAT_0033a018,uVar10,1);
        if (_DAT_04192458 != 0 && _DAT_04192468 != 0) {
          func_0x03f1ff30(_DAT_041924c0);
          auVar1 = _DAT_04192440;
          DAT_04192440 = 1;
          auVar4 = _DAT_04192440;
          DAT_04192440_1._5_10_ = auVar1._6_10_;
          _DAT_04192440 = auVar4._0_5_;
          DAT_04192445 = param_5;
          auVar4 = _DAT_04192440;
          DAT_04192440_1._10_5_ = auVar1._11_5_;
          _DAT_04192440 = auVar4._0_10_;
          DAT_0419244a = 0;
          _DAT_0419244c = param_4;
          DAT_041924b9 = 0;
          auStack_b8 = ZEXT1232(ZEXT812(0));
          auStack_98 = auStack_b8;
          func_0x03f19900(auStack_c8);
          func_0x03f0f020(auStack_c8);
          func_0x03f0e470(auStack_c8);
          DAT_041924ba = 1;
          if (_DAT_04192398 != _DAT_04192390) {
            _DAT_04192398 = _DAT_04192390;
          }
          func_0x03f0e8d0(0x41923b8,_DAT_041923c8);
          piVar3 = _DAT_041923a8;
          _DAT_041923c8 = 0;
          _DAT_041923d0 = 0x41923c0;
          _DAT_041923d8 = 0x41923c0;
          _DAT_041923e0 = 0;
          if (_DAT_041923a8 != (int *)0x0) {
            LOCK();
            *_DAT_041923a8 = *_DAT_041923a8 + -1;
            UNLOCK();
            if (*piVar3 == 0) {
              func_0x03f64ee0(*(long *)(piVar3 + 6) + 0x1720);
            }
          }
          piVar3 = _DAT_041923b0;
          _DAT_041923a8 = (int *)0x0;
          if (_DAT_041923b0 != (int *)0x0) {
            LOCK();
            *_DAT_041923b0 = *_DAT_041923b0 + -1;
            UNLOCK();
            if (*piVar3 == 0) {
              func_0x03f64ee0(*(long *)(piVar3 + 6) + 0x1720);
            }
          }
          piVar3 = _DAT_041923e8;
          _DAT_041923b0 = (int *)0x0;
          if (_DAT_041923e8 != (int *)0x0) {
            LOCK();
            *_DAT_041923e8 = *_DAT_041923e8 + -1;
            UNLOCK();
            if (*piVar3 == 0) {
              func_0x03f64ee0(*(long *)(piVar3 + 6) + 0x1720);
            }
          }
          _DAT_041923e8 = (int *)0x0;
          DAT_041924b8 = 0;
          return 1;
        }
        cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_00359401);
        puVar2 = PTR_stderr_0416b350;
        if (cVar6 == '\0') {
          func_0x03fe02c0(&UNK_003d068b,0x1f,1,*(undefined8 *)PTR_stderr_0416b350);
          func_0x03fe0200(*(undefined8 *)puVar2);
        }
        if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
          func_0x03f0e940(&DAT_041d2540);
          func_0x03fe0250(&DAT_041d2548);
        }
        if (DAT_041d2540 == '\x01') {
          pcVar12 = (code *)swi(3);
          uVar10 = (*pcVar12)();
          return uVar10;
        }
      }
      goto LAB_03f09af5;
    }
  }
  cVar6 = func_0x03f27150(&UNK_003ca93d,&UNK_003642bd);
  puVar2 = PTR_stderr_0416b350;
  if (cVar6 == '\0') {
    func_0x03fe02c0(&UNK_003ad765,0x26,1,*(undefined8 *)PTR_stderr_0416b350);
    func_0x03fe0200(*(undefined8 *)puVar2);
  }
  if ((DAT_041d2548 == '\0') && (iVar7 = func_0x03fe0230(&DAT_041d2548), iVar7 != 0)) {
    func_0x03f0e940(&DAT_041d2540);
    func_0x03fe0250(&DAT_041d2548);
  }
  if (DAT_041d2540 == '\x01') {
    pcVar12 = (code *)swi(3);
    uVar10 = (*pcVar12)();
    return uVar10;
  }
LAB_03f09af5:
  func_0x03f0a4b0();
  return 0;
}

