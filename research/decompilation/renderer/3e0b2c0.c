
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0b2c0(uint param_1,uint param_2,char param_3)

{
  uint uVar1;
  long *plVar2;
  code *pcVar3;
  long lVar4;
  long *plVar5;
  uint uVar6;
  int iVar7;
  ulong uVar8;
  undefined8 uVar9;
  long lVar10;
  long *plVar11;
  ulong uVar12;
  uint *puVar13;
  uint *puVar14;
  uint uVar15;
  long *unaff_R15;
  long *plStack_80;
  long *plStack_78;
  undefined8 uStack_70;
  long alStack_68 [2];
  int *piStack_58;
  long *plStack_50;
  long *plStack_48;
  long *plStack_40;
  undefined8 uStack_38;
  long lStack_30;
  
  lVar10 = _DAT_041922f0;
  plVar2 = (long *)_DAT_041924c8[0xb019];
  if (((long *)(ulong)_DAT_0419233c <= plVar2) || (param_2 == 0)) {
    return;
  }
  uVar12 = _DAT_041922f8 - _DAT_041922f0 >> 2;
  uVar15 = param_1 >> 3;
  if (uVar12 <= uVar15) {
    return;
  }
  uVar8 = ((ulong)param_1 + (ulong)param_2) - 1 >> 3;
  uVar12 = uVar12 - 1;
  if (uVar8 <= uVar12) {
    uVar12 = uVar8;
  }
  plStack_40 = (long *)0x3f0b33b;
  uVar6 = func_0x03f0f2a0((ulong)uVar15,uVar12);
  plVar5 = _DAT_041924c8;
  plVar11 = (long *)(ulong)uVar6;
  if (param_3 != '\0') {
    uVar8 = (ulong)(uVar15 << 2);
    puVar14 = (uint *)(lVar10 + uVar8);
    lVar10 = uVar12 * 4 - uVar8;
    if ((lVar10 != 0) && (uVar8 != uVar12 * 4 + 4)) {
      uVar15 = *puVar14;
      puVar13 = puVar14;
      do {
        puVar13 = puVar13 + 1;
        uVar1 = *puVar13;
        if (uVar15 < uVar1) {
          puVar14 = puVar13;
        }
        if (uVar1 < uVar15) {
          uVar1 = uVar15;
        }
        uVar15 = uVar1;
        lVar10 = lVar10 + -4;
      } while (lVar10 != 0);
    }
    plVar11 = (long *)(ulong)*puVar14;
    if (*puVar14 < uVar6) {
      plVar11 = (long *)(ulong)uVar6;
    }
  }
  if (plVar11 <= plVar2) {
    return;
  }
  if ((long *)_DAT_041924c8[0xb018] < plVar11) {
    lStack_30 = _DAT_041924c8[0xb018] + 1;
    _DAT_041924c8[0xb018] = lStack_30;
    uStack_38 = CONCAT44(0x1000000,(undefined4)uStack_38);
    if (*(char *)((long)plVar5 + 0x581f1) == '\x01') {
      plStack_40 = (long *)0x3f0b3d4;
      func_0x03f94a80();
    }
    else {
      plStack_40 = (long *)0x3f0b3f9;
      func_0x03fa7200(plVar5 + 0xaffb,3,(long)&uStack_38 + 4);
    }
  }
  plVar2 = _DAT_041924c8;
  plStack_80 = (long *)0x0;
  piStack_58 = (int *)0x0;
  if ((char)_DAT_041924c8[0xb03e] == '\x01') {
    lVar10 = *_DAT_041924c8;
    unaff_R15 = (long *)(lVar10 + 0x3158);
    iVar7 = func_0x03fdfd90(unaff_R15);
    if (iVar7 == 0) {
      func_0x03f33880(&plStack_78,lVar10);
      func_0x03fdfda0(unaff_R15);
      plStack_80 = plStack_78;
      goto code_r0x03f94f56;
    }
  }
  else {
code_r0x03f94f56:
    plStack_78 = plVar2 + 0xb026;
    iVar7 = func_0x03fdfd90();
    if (iVar7 == 0) {
      uStack_70 = CONCAT71(uStack_70._1_7_,1);
      if ((long *)plVar2[0xb019] < plVar11) {
        do {
          func_0x03fe0390(plVar2 + 0xb02b,&plStack_78);
        } while ((long *)plVar2[0xb019] < plVar11);
      }
      if (((char)uStack_70 == '\x01') && (plStack_78 != (long *)0x0)) {
        func_0x03fdfda0();
      }
      if ((char)plVar2[0xb03e] != '\x01') {
code_r0x03f95128:
        if (piStack_58 != (int *)0x0) {
          LOCK();
          *piStack_58 = *piStack_58 + -1;
          UNLOCK();
          if (*piStack_58 == 0) {
            func_0x03f8a2a0(*(long *)(piStack_58 + 2) + 0x19e0);
          }
        }
        if (plStack_80 != (long *)0x0) {
          LOCK();
          *(int *)plStack_80 = (int)*plStack_80 + -1;
          UNLOCK();
          if ((int)*plStack_80 == 0) {
            func_0x03f8a2a0(plStack_80[1] + 0x19e0);
          }
        }
        return;
      }
      unaff_R15 = (long *)*plVar2;
      plVar11 = unaff_R15 + 0x62b;
      iVar7 = func_0x03fdfd90(plVar11);
      if (iVar7 == 0) {
        func_0x03f33880(&plStack_78,unaff_R15);
        func_0x03fdfda0(plVar11);
        if (piStack_58 != (int *)0x0) {
          LOCK();
          *piStack_58 = *piStack_58 + -1;
          UNLOCK();
          if (*piStack_58 == 0) {
            func_0x03f8a2a0(*(long *)(piStack_58 + 2) + 0x19e0);
          }
        }
        lVar10 = *plVar2;
        uStack_38 = 7;
        lStack_30 = 0x55504320504452;
        plStack_48 = plStack_80;
        plStack_80 = (long *)0x0;
        plStack_50 = plStack_78;
        piStack_58 = (int *)0x0;
        plStack_40 = &lStack_30;
        plStack_78 = (long *)func_0x03fe0150(0x12);
        lVar4 = _UNK_00364837;
        *plStack_78 = _UNK_0036482f;
        plStack_78[1] = lVar4;
        alStack_68[0] = 0x11;
        *(undefined1 *)(plStack_78 + 2) = 0x65;
        uStack_70 = 0x11;
        *(undefined1 *)((long)plStack_78 + 0x11) = 0;
        func_0x03f3f9d0(lVar10,&plStack_40,&plStack_48,&plStack_50,&plStack_78,0);
        if (plStack_78 != alStack_68) {
          func_0x03fe01a0(plStack_78,alStack_68[0] + 1);
        }
        if (plStack_50 != (long *)0x0) {
          LOCK();
          *(int *)plStack_50 = (int)*plStack_50 + -1;
          UNLOCK();
          if ((int)*plStack_50 == 0) {
            func_0x03f8a2a0(plStack_50[1] + 0x19e0);
          }
        }
        if (plStack_48 != (long *)0x0) {
          LOCK();
          *(int *)plStack_48 = (int)*plStack_48 + -1;
          UNLOCK();
          if ((int)*plStack_48 == 0) {
            func_0x03f8a2a0(plStack_48[1] + 0x19e0);
          }
        }
        if (plStack_40 != &lStack_30) {
          func_0x03fe01a0(plStack_40,lStack_30 + 1);
        }
        goto code_r0x03f95128;
      }
      goto code_r0x03f9517c;
    }
    iVar7 = func_0x03fe02b0(iVar7);
  }
  iVar7 = func_0x03fe02b0(iVar7);
code_r0x03f9517c:
  uVar9 = func_0x03fe02b0(iVar7);
  uVar9 = func_0x03f0e460(uVar9);
  uVar9 = func_0x03f0e460(uVar9);
  uVar9 = func_0x03f0e460(uVar9);
  uVar9 = func_0x03f0e460(uVar9);
  uVar9 = func_0x03f0e460(uVar9);
  if (plStack_78 != unaff_R15) {
    func_0x03fe01a0(plStack_78,alStack_68[0] + 1);
  }
  func_0x03f1ecd0(&plStack_50);
  func_0x03f1ecd0(&plStack_48);
  if (plStack_40 != plVar11) {
    func_0x03fe01a0(plStack_40,lStack_30 + 1);
  }
  func_0x03f1ecd0(&piStack_58);
  func_0x03f1ecd0(&plStack_80);
  func_0x03fdfb90(uVar9);
  pcVar3 = (code *)swi(3);
  (*pcVar3)();
  return;
}

