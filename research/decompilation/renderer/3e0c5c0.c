
/* WARNING: Possible PIC construction at 0x03f0c705: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x03f0c70a) */
/* WARNING: Removing unreachable block (ram,0x03f0c819) */
/* WARNING: Removing unreachable block (ram,0x03f0c826) */
/* WARNING: Removing unreachable block (ram,0x03f0c717) */
/* WARNING: Removing unreachable block (ram,0x03f0c833) */
/* WARNING: Removing unreachable block (ram,0x03f0c83c) */
/* WARNING: Removing unreachable block (ram,0x03f0c860) */
/* WARNING: Removing unreachable block (ram,0x03f0c864) */
/* WARNING: Removing unreachable block (ram,0x03f0c86d) */
/* WARNING: Removing unreachable block (ram,0x03f0c87e) */
/* WARNING: Removing unreachable block (ram,0x03f0c889) */
/* WARNING: Removing unreachable block (ram,0x03f0c88d) */
/* WARNING: Removing unreachable block (ram,0x03f0c875) */
/* WARNING: Removing unreachable block (ram,0x03f0c8a1) */
/* WARNING: Removing unreachable block (ram,0x03f0c8aa) */
/* WARNING: Removing unreachable block (ram,0x03f0c8cc) */
/* WARNING: Removing unreachable block (ram,0x03f0c8da) */
/* WARNING: Removing unreachable block (ram,0x03f0c8de) */
/* WARNING: Removing unreachable block (ram,0x03f0c8e6) */
/* WARNING: Removing unreachable block (ram,0x03f0c8e9) */
/* WARNING: Removing unreachable block (ram,0x03f0c904) */
/* WARNING: Removing unreachable block (ram,0x03f0ccff) */
/* WARNING: Removing unreachable block (ram,0x03f0cd22) */
/* WARNING: Removing unreachable block (ram,0x03f0cd3b) */
/* WARNING: Removing unreachable block (ram,0x03f0cd5f) */
/* WARNING: Removing unreachable block (ram,0x03f0cd64) */
/* WARNING: Removing unreachable block (ram,0x03f0cd1d) */
/* WARNING: Removing unreachable block (ram,0x03f0cd6a) */
/* WARNING: Removing unreachable block (ram,0x03f0cd7a) */
/* WARNING: Removing unreachable block (ram,0x03f0cd89) */
/* WARNING: Removing unreachable block (ram,0x03f0c91d) */
/* WARNING: Removing unreachable block (ram,0x03f0cd8e) */
/* WARNING: Removing unreachable block (ram,0x03f0cd96) */
/* WARNING: Removing unreachable block (ram,0x03f0cda2) */
/* WARNING: Removing unreachable block (ram,0x03f0c729) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0c5c0(int param_1,int param_2,uint param_3,int param_4)

{
  uint *puVar1;
  uint *puVar2;
  long lVar3;
  uint uVar4;
  ulong uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  long lVar9;
  ulong uVar10;
  uint uVar11;
  ulong uVar13;
  ulong uVar14;
  uint uVar15;
  uint uVar16;
  ulong uVar17;
  long lVar18;
  uint *puVar19;
  long lVar20;
  ulong uVar21;
  uint uVar22;
  undefined8 uVar23;
  uint uVar12;
  
  uVar7 = _DAT_041924b0;
  lVar3 = lRam0000000004192308;
  lVar18 = _DAT_041922f0;
  lVar20 = _DAT_041922d8;
  uVar15 = _DAT_041d2510 - 1;
  if (_DAT_041d2510 == 0) {
    uVar15 = 0;
  }
  uVar4 = _DAT_041d250c & _DAT_04192480 - 1U;
  uVar22 = _DAT_04192480 - 1U & _DAT_041d2508;
  uVar5 = (ulong)uVar22;
  lVar9 = *(long *)(_DAT_041924c8 + 0x580c0) + 1;
  if (_DAT_041d24ec < param_4) {
    param_4 = _DAT_041d24ec;
  }
  if ((param_4 < 0) || (_DAT_041924b0 < 2 && *(char *)(_DAT_041924c8 + 0x581f3) == '\x01'))
  goto LAB_03f0cbf8;
  uVar8 = (uint)lVar9;
  if (*(char *)(_DAT_041924c8 + 0x581f3) != '\0') {
    iVar6 = (param_4 + 1) * _DAT_041d2514;
    if (iVar6 << (uVar15 & 0x1f) != 0) {
      uVar14 = (ulong)uVar4;
      uVar13 = (uint)(iVar6 << (uVar15 & 0x1f)) + uVar14;
      uVar11 = uVar4;
      lVar20 = lVar9;
      if ((_DAT_041d2558 == lVar9) && (_DAT_041d2560 == uVar4)) {
        uVar11 = _DAT_041d2560;
        lVar20 = _DAT_041d2558;
        uVar14 = _DAT_041d2568;
      }
      _DAT_041d2558 = lVar20;
      _DAT_041d2560 = uVar11;
      _DAT_041d2568 = uVar14;
      if (uVar14 < uVar13) {
        uVar17 = _DAT_041922f8 - _DAT_041922f0 >> 2;
        uVar14 = uVar14 >> 3;
        _DAT_041d2568 = uVar13;
        if (uVar14 < uVar17) {
          uVar13 = uVar13 - 1 >> 3;
          uVar17 = uVar17 - 1;
          if (uVar13 <= uVar17) {
            uVar17 = uVar13;
          }
          if (_DAT_0419233c <= uVar8) {
            _DAT_0419233c = uVar8;
          }
          lVar20 = uVar14 * 4;
          if (lVar20 != uVar17 * 4 + 4) {
            puVar1 = (uint *)(lVar20 + _DAT_041922f0);
            uVar14 = uVar17 * 4 + uVar14 * -4;
            puVar19 = puVar1;
            if (0x1b < uVar14) {
              uVar13 = (uVar14 >> 2) + 1;
              if (uVar14 < 0x7c) {
                uVar14 = 0;
              }
              else {
                uVar14 = uVar13 & 0x7fffffffffffffe0;
                puVar19 = (uint *)(lVar20 + _DAT_041922f0 + uVar14 * 4);
                lVar20 = lVar20 + _DAT_041922f0;
                uVar21 = 0;
                do {
                  puVar2 = (uint *)(lVar20 + uVar21 * 4);
                  *puVar2 = uVar8;
                  puVar2[1] = uVar8;
                  puVar2[2] = uVar8;
                  puVar2[3] = uVar8;
                  puVar2[4] = uVar8;
                  puVar2[5] = uVar8;
                  puVar2[6] = uVar8;
                  puVar2[7] = uVar8;
                  puVar2 = (uint *)(lVar20 + 0x20 + uVar21 * 4);
                  *puVar2 = uVar8;
                  puVar2[1] = uVar8;
                  puVar2[2] = uVar8;
                  puVar2[3] = uVar8;
                  puVar2[4] = uVar8;
                  puVar2[5] = uVar8;
                  puVar2[6] = uVar8;
                  puVar2[7] = uVar8;
                  puVar2 = (uint *)(lVar20 + 0x40 + uVar21 * 4);
                  *puVar2 = uVar8;
                  puVar2[1] = uVar8;
                  puVar2[2] = uVar8;
                  puVar2[3] = uVar8;
                  puVar2[4] = uVar8;
                  puVar2[5] = uVar8;
                  puVar2[6] = uVar8;
                  puVar2[7] = uVar8;
                  puVar2 = (uint *)(lVar20 + 0x60 + uVar21 * 4);
                  *puVar2 = uVar8;
                  puVar2[1] = uVar8;
                  puVar2[2] = uVar8;
                  puVar2[3] = uVar8;
                  puVar2[4] = uVar8;
                  puVar2[5] = uVar8;
                  puVar2[6] = uVar8;
                  puVar2[7] = uVar8;
                  uVar21 = uVar21 + 0x20;
                } while (uVar14 != uVar21);
                if (uVar13 == uVar14) goto LAB_03f0c9f4;
                if ((uVar13 & 0x18) == 0) goto LAB_03f0c9cb;
              }
              uVar21 = uVar13 & 0x7ffffffffffffff8;
              puVar19 = puVar1 + uVar21;
              do {
                puVar2 = puVar1 + uVar14;
                *puVar2 = uVar8;
                puVar2[1] = uVar8;
                puVar2[2] = uVar8;
                puVar2[3] = uVar8;
                puVar2[4] = uVar8;
                puVar2[5] = uVar8;
                puVar2[6] = uVar8;
                puVar2[7] = uVar8;
                uVar14 = uVar14 + 8;
              } while (uVar21 != uVar14);
              if (uVar13 == uVar21) goto LAB_03f0c9f4;
            }
LAB_03f0c9cb:
            do {
              *puVar19 = uVar8;
              puVar19 = puVar19 + 1;
            } while (puVar19 != (uint *)(uVar17 * 4 + 4 + lVar18));
          }
        }
      }
    }
LAB_03f0c9f4:
    lVar20 = _DAT_041922f0;
    if (((uVar7 < 2) && (DAT_041d2550 != 0)) && ((DAT_041d251c == '\0' && (DAT_041d251d == '\0'))))
    goto LAB_03f0cbf8;
    uVar11 = iVar6 * 2;
    if (3 < (_DAT_041d2508 ^ _DAT_041d250c)) {
      uVar16 = 4 >> (uVar15 & 0x1f);
      uVar16 = (uVar22 & 0xfffffffc) + (-uVar16 & (iVar6 + uVar16) - 1) * 2;
      uVar12 = uVar11 + uVar22;
      if (uVar11 + uVar22 <= uVar16) {
        uVar12 = uVar16;
      }
      uVar11 = uVar12 - uVar22;
    }
    if (uVar11 == 0) goto LAB_03f0cbf8;
    uVar13 = uVar11 + uVar5;
    lVar18 = lVar9;
    uVar14 = uVar5;
    if ((_DAT_041d2570 == lVar9) && (_DAT_041d2578 == uVar22)) {
      lVar18 = _DAT_041d2570;
      uVar22 = _DAT_041d2578;
      uVar14 = _DAT_041d2580;
    }
    _DAT_041d2580 = uVar14;
    _DAT_041d2578 = uVar22;
    _DAT_041d2570 = lVar18;
    if (uVar13 <= _DAT_041d2580) goto LAB_03f0cbf8;
    uVar14 = _DAT_041922f8 - _DAT_041922f0 >> 2;
    uVar17 = _DAT_041d2580 >> 3;
    _DAT_041d2580 = uVar13;
    if (uVar14 <= uVar17) goto LAB_03f0cbf8;
    uVar13 = uVar13 - 1 >> 3;
    uVar14 = uVar14 - 1;
    if (uVar13 <= uVar14) {
      uVar14 = uVar13;
    }
    if (_DAT_0419233c <= uVar8) {
      _DAT_0419233c = uVar8;
    }
    lVar18 = uVar17 * 4;
    if (lVar18 == uVar14 * 4 + 4) goto LAB_03f0cbf8;
    puVar1 = (uint *)(_DAT_041922f0 + lVar18);
    uVar13 = uVar14 * 4 + uVar17 * -4;
    puVar19 = puVar1;
    if (0x1b < uVar13) {
      uVar17 = (uVar13 >> 2) + 1;
      if (uVar13 < 0x7c) {
        uVar13 = 0;
      }
      else {
        uVar13 = uVar17 & 0x7fffffffffffffe0;
        puVar19 = (uint *)(_DAT_041922f0 + lVar18 + uVar13 * 4);
        lVar18 = lVar18 + _DAT_041922f0;
        uVar21 = 0;
        do {
          puVar2 = (uint *)(lVar18 + uVar21 * 4);
          *puVar2 = uVar8;
          puVar2[1] = uVar8;
          puVar2[2] = uVar8;
          puVar2[3] = uVar8;
          puVar2[4] = uVar8;
          puVar2[5] = uVar8;
          puVar2[6] = uVar8;
          puVar2[7] = uVar8;
          puVar2 = (uint *)(lVar18 + 0x20 + uVar21 * 4);
          *puVar2 = uVar8;
          puVar2[1] = uVar8;
          puVar2[2] = uVar8;
          puVar2[3] = uVar8;
          puVar2[4] = uVar8;
          puVar2[5] = uVar8;
          puVar2[6] = uVar8;
          puVar2[7] = uVar8;
          puVar2 = (uint *)(lVar18 + 0x40 + uVar21 * 4);
          *puVar2 = uVar8;
          puVar2[1] = uVar8;
          puVar2[2] = uVar8;
          puVar2[3] = uVar8;
          puVar2[4] = uVar8;
          puVar2[5] = uVar8;
          puVar2[6] = uVar8;
          puVar2[7] = uVar8;
          puVar2 = (uint *)(lVar18 + 0x60 + uVar21 * 4);
          *puVar2 = uVar8;
          puVar2[1] = uVar8;
          puVar2[2] = uVar8;
          puVar2[3] = uVar8;
          puVar2[4] = uVar8;
          puVar2[5] = uVar8;
          puVar2[6] = uVar8;
          puVar2[7] = uVar8;
          uVar21 = uVar21 + 0x20;
        } while (uVar13 != uVar21);
        if (uVar17 == uVar13) goto LAB_03f0cbf8;
        if ((uVar17 & 0x18) == 0) goto LAB_03f0cbd6;
      }
      uVar21 = uVar17 & 0x7ffffffffffffff8;
      puVar19 = puVar1 + uVar21;
      do {
        puVar2 = puVar1 + uVar13;
        *puVar2 = uVar8;
        puVar2[1] = uVar8;
        puVar2[2] = uVar8;
        puVar2[3] = uVar8;
        puVar2[4] = uVar8;
        puVar2[5] = uVar8;
        puVar2[6] = uVar8;
        puVar2[7] = uVar8;
        uVar13 = uVar13 + 8;
      } while (uVar21 != uVar13);
      if (uVar17 == uVar21) goto LAB_03f0cbf8;
    }
LAB_03f0cbd6:
    do {
      *puVar19 = uVar8;
      puVar19 = puVar19 + 1;
    } while (puVar19 != (uint *)(lVar20 + uVar14 * 4 + 4));
LAB_03f0cbf8:
    if (*(int *)(&DAT_041d24e0 + (ulong)(_DAT_041d24f8 < 2) * 8) < param_2) {
      param_2 = *(int *)(&DAT_041d24e0 + (ulong)(_DAT_041d24f8 < 2) * 8);
    }
    iVar6 = _DAT_041d24d8;
    if (_DAT_041d24d8 < param_1) {
      iVar6 = param_1;
    }
    if (_DAT_041d2514 + -1 <= param_2) {
      param_2 = _DAT_041d2514 + -1;
    }
    uVar22 = _DAT_041d24dc;
    if ((int)_DAT_041d24dc < (int)param_3) {
      uVar22 = param_3;
    }
    if ((int)uVar22 <= param_4 && iVar6 <= param_2) {
      func_0x03f0fb00(uVar4,_DAT_041d2514,1 << (uVar15 & 0x1f),iVar6,param_2,uVar22,param_4,1,lVar9)
      ;
      if (DAT_041d251d == '\x01') {
        uVar23 = 1;
      }
      else {
        if (DAT_041d251c != '\x01' || 1 < uVar7) {
          return;
        }
        uVar23 = 0;
      }
      func_0x03f0fb00(uVar5,_DAT_041d2514,2,iVar6,param_2,uVar22,param_4,uVar23,lVar9);
    }
    return;
  }
  if (param_4 < (int)_DAT_041d24dc) {
    return;
  }
  uVar7 = ~((int)_DAT_041d24dc >> 0x1f) & _DAT_041d24dc;
  iVar6 = ((param_4 - uVar7) + 1) * _DAT_041d2514;
  uVar4 = (_DAT_041d2514 * uVar7 << (uVar15 & 0x1f)) + uVar4;
  if (iVar6 << (uVar15 & 0x1f) == 0) {
    return;
  }
  uVar13 = (ulong)uVar4;
  uVar14 = (ulong)(uint)(iVar6 << (uVar15 & 0x1f));
  uVar5 = uVar14 + uVar13 + 0x3ff & 0xfffffffffffffc00;
  if ((DAT_041d2550 ^ 1) == 0) {
    uVar5 = uVar14 + uVar13;
  }
  if (((_DAT_041d2558 != lVar9) || (_DAT_041d2560 != uVar4)) &&
     (_DAT_041d2558 = lVar9, _DAT_041d2560 = uVar4, _DAT_041d2568 = (ulong)(uVar4 & 0xfffffc00),
     (DAT_041d2550 ^ 1) == 0)) {
    _DAT_041d2568 = uVar13;
  }
  if (uVar5 <= _DAT_041d2568) {
    return;
  }
  _DAT_041d2568 = _DAT_041d2568 & 0xffffffffffffffe0;
  uVar14 = uVar5 + 0x1f & 0xffffffffffffffe0;
  if (uVar14 == _DAT_041d2568) {
    _DAT_041d2568 = uVar5;
    return;
  }
  uVar13 = _DAT_041922f8 - _DAT_041922f0 >> 2;
  if (uVar13 <= _DAT_041d2568 >> 3) {
    _DAT_041d2568 = uVar5;
    return;
  }
  uVar14 = uVar14 - 8 >> 3;
  uVar13 = uVar13 - 1;
  if (uVar14 <= uVar13) {
    uVar13 = uVar14;
  }
  if (_DAT_0419233c <= uVar8) {
    _DAT_0419233c = uVar8;
  }
  uVar17 = _DAT_041d2568 >> 1;
  uVar14 = uVar13 * 4 + 4;
  if (_DAT_04192338 == 0) {
    if (uVar17 == uVar14) {
      _DAT_041d2568 = uVar5;
      return;
    }
    puVar1 = (uint *)(_DAT_041922d8 + uVar17);
    uVar13 = uVar13 * 4 - uVar17;
    puVar19 = puVar1;
    if (0x1b < uVar13) {
      uVar21 = (uVar13 >> 2) + 1;
      if (uVar13 < 0x7c) {
        uVar13 = 0;
      }
      else {
        uVar13 = uVar21 & 0x7fffffffffffffe0;
        lVar18 = uVar17 + _DAT_041922d8;
        uVar17 = 0;
        do {
          puVar19 = (uint *)(lVar18 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar18 + 0x20 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar18 + 0x40 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar18 + 0x60 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          uVar17 = uVar17 + 0x20;
        } while (uVar13 != uVar17);
        if (uVar21 == uVar13) {
          _DAT_041d2568 = uVar5;
          return;
        }
        puVar19 = puVar1 + uVar13;
        if ((uVar21 & 0x18) == 0) goto code_r0x03f0fad4;
      }
      uVar17 = uVar21 & 0x7ffffffffffffff8;
      do {
        puVar19 = puVar1 + uVar13;
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        uVar13 = uVar13 + 8;
      } while (uVar17 != uVar13);
      puVar19 = puVar1 + uVar17;
      if (uVar21 == uVar17) {
        _DAT_041d2568 = uVar5;
        return;
      }
    }
code_r0x03f0fad4:
    do {
      *puVar19 = uVar8;
      puVar19 = puVar19 + 1;
    } while (puVar19 != (uint *)(lVar20 + uVar14));
    _DAT_041d2568 = uVar5;
    return;
  }
  if (uVar17 != uVar14) {
    puVar1 = (uint *)(lRam0000000004192308 + uVar17);
    uVar21 = uVar13 * 4 - uVar17;
    puVar19 = puVar1;
    if (0x1b < uVar21) {
      uVar10 = (uVar21 >> 2) + 1;
      if (uVar21 < 0x7c) {
        uVar21 = 0;
      }
      else {
        uVar21 = uVar10 & 0x7fffffffffffffe0;
        lVar20 = uVar17 + lRam0000000004192308;
        uVar17 = 0;
        do {
          puVar19 = (uint *)(lVar20 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar20 + 0x20 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar20 + 0x40 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          puVar19 = (uint *)(lVar20 + 0x60 + uVar17 * 4);
          *puVar19 = uVar8;
          puVar19[1] = uVar8;
          puVar19[2] = uVar8;
          puVar19[3] = uVar8;
          puVar19[4] = uVar8;
          puVar19[5] = uVar8;
          puVar19[6] = uVar8;
          puVar19[7] = uVar8;
          uVar17 = uVar17 + 0x20;
        } while (uVar21 != uVar17);
        if (uVar10 == uVar21) goto code_r0x03f0f943;
        puVar19 = puVar1 + uVar21;
        if ((uVar10 & 0x18) == 0) goto code_r0x03f0f924;
      }
      uVar17 = uVar10 & 0x7ffffffffffffff8;
      do {
        puVar19 = puVar1 + uVar21;
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        uVar21 = uVar21 + 8;
      } while (uVar17 != uVar21);
      puVar19 = puVar1 + uVar17;
      if (uVar10 == uVar17) goto code_r0x03f0f943;
    }
code_r0x03f0f924:
    do {
      *puVar19 = uVar8;
      puVar19 = puVar19 + 1;
    } while (puVar19 != (uint *)(lVar3 + uVar14));
  }
code_r0x03f0f943:
  lVar20 = _DAT_041922d8;
  uVar14 = (_DAT_041d2568 >> 3) >> ((ulong)_DAT_04192338 & 0x3f);
  lVar18 = uVar14 * 4;
  uVar13 = uVar13 >> ((ulong)_DAT_04192338 & 0x3f);
  if (lVar18 == uVar13 * 4 + 4) {
    _DAT_041d2568 = uVar5;
    return;
  }
  puVar1 = (uint *)(_DAT_041922d8 + lVar18);
  uVar14 = uVar13 * 4 + uVar14 * -4;
  puVar19 = puVar1;
  if (0x1b < uVar14) {
    uVar17 = (uVar14 >> 2) + 1;
    if (uVar14 < 0x7c) {
      uVar14 = 0;
    }
    else {
      uVar14 = uVar17 & 0x7fffffffffffffe0;
      lVar18 = lVar18 + _DAT_041922d8;
      uVar21 = 0;
      do {
        puVar19 = (uint *)(lVar18 + uVar21 * 4);
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        puVar19 = (uint *)(lVar18 + 0x20 + uVar21 * 4);
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        puVar19 = (uint *)(lVar18 + 0x40 + uVar21 * 4);
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        puVar19 = (uint *)(lVar18 + 0x60 + uVar21 * 4);
        *puVar19 = uVar8;
        puVar19[1] = uVar8;
        puVar19[2] = uVar8;
        puVar19[3] = uVar8;
        puVar19[4] = uVar8;
        puVar19[5] = uVar8;
        puVar19[6] = uVar8;
        puVar19[7] = uVar8;
        uVar21 = uVar21 + 0x20;
      } while (uVar14 != uVar21);
      if (uVar17 == uVar14) {
        _DAT_041d2568 = uVar5;
        return;
      }
      puVar19 = puVar1 + uVar14;
      if ((uVar17 & 0x18) == 0) goto code_r0x03f0fa38;
    }
    uVar21 = uVar17 & 0x7ffffffffffffff8;
    do {
      puVar19 = puVar1 + uVar14;
      *puVar19 = uVar8;
      puVar19[1] = uVar8;
      puVar19[2] = uVar8;
      puVar19[3] = uVar8;
      puVar19[4] = uVar8;
      puVar19[5] = uVar8;
      puVar19[6] = uVar8;
      puVar19[7] = uVar8;
      uVar14 = uVar14 + 8;
    } while (uVar21 != uVar14);
    puVar19 = puVar1 + uVar21;
    if (uVar17 == uVar21) {
      _DAT_041d2568 = uVar5;
      return;
    }
  }
code_r0x03f0fa38:
  do {
    *puVar19 = uVar8;
    puVar19 = puVar19 + 1;
  } while (puVar19 != (uint *)(lVar20 + uVar13 * 4 + 4));
  _DAT_041d2568 = uVar5;
  return;
}

