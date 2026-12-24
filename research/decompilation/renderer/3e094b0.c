
/* WARNING: Possible PIC construction at 0x03f0962b: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x03f09630) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f094b0(undefined8 *param_1)

{
  code *pcVar1;
  ulong uVar2;
  long lVar3;
  undefined8 *puVar4;
  long lVar5;
  long *plVar6;
  long *plVar7;
  ulong uVar8;
  
  plVar7 = _DAT_04192418;
  uVar2 = _DAT_041923f8;
  puVar4 = _DAT_041923f0;
  if (_DAT_04192420 == _DAT_04192430 + -1) {
    lVar3 = (long)_DAT_04192438 - (long)_DAT_04192418;
    lVar5 = lVar3 >> 3;
    if ((_DAT_04192410 - _DAT_04192400 >> 3) + ((long)_DAT_04192420 - (long)_DAT_04192428 >> 3) +
        (lVar5 + -1 + (ulong)(_DAT_04192438 == (long *)0x0)) * 0x40 == 0x1fffffffffffffff) {
LAB_03f09772:
      func_0x03fe0180(&UNK_0039dd48);
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
    if (_DAT_041923f8 - ((long)_DAT_04192438 - (long)_DAT_041923f0 >> 3) < 2) {
      plVar6 = (long *)(lVar5 + 2);
      if (_DAT_041923f8 <= lVar5 * 2 + 4U) {
        uVar8 = _DAT_041923f8 * 2 + (ulong)(_DAT_041923f8 == 0) + 2;
        if (uVar8 >> 0x3c == 0) {
          lVar5 = func_0x03fe0150(uVar8 * 8);
          plVar6 = (long *)(lVar5 + (uVar8 - (long)plVar6 & 0xfffffffffffffffe) * 4);
          lVar3 = lVar3 + 8;
          if (lVar3 < 9) goto LAB_03f0972d;
          func_0x03fdfbc0(plVar6,plVar7,lVar3);
        }
        else {
          if (uVar8 < 0x2000000000000000) {
            func_0x03fe0190();
            goto LAB_03f09772;
          }
          func_0x03fe0340();
LAB_03f0972d:
          if (lVar3 == 8) {
            *plVar6 = *plVar7;
          }
        }
        lVar3 = uVar2 << 3;
        goto SUB_03fe01a0;
      }
      plVar7 = (long *)((_DAT_041923f8 - (long)plVar6 & 0xfffffffffffffffe) * 4 +
                       (long)_DAT_041923f0);
      if (plVar7 < _DAT_04192418) {
        lVar3 = (long)_DAT_04192438 + (8 - (long)_DAT_04192418);
        plVar6 = plVar7;
        if (lVar3 < 9) {
          if (lVar3 == 8) {
            *plVar7 = *_DAT_04192418;
          }
        }
        else {
LAB_03f09663:
          func_0x03fdfbc0(plVar6,_DAT_04192418,lVar3);
        }
      }
      else {
        lVar3 = (long)_DAT_04192438 + (8 - (long)_DAT_04192418);
        if (1 < lVar3 >> 3) {
          plVar6 = plVar7 + ((lVar5 + 1) - (lVar3 >> 3));
          goto LAB_03f09663;
        }
        if (lVar3 == 8) {
          plVar7[lVar5] = *_DAT_04192418;
        }
      }
      _DAT_04192408 = *plVar7;
      _DAT_04192410 = _DAT_04192408 + 0x200;
      _DAT_04192438 = plVar7 + lVar5;
      _DAT_04192428 = (undefined8 *)plVar7[lVar5];
      _DAT_04192430 = _DAT_04192428 + 0x40;
      _DAT_04192418 = plVar7;
    }
    plVar7 = _DAT_04192438;
    lVar3 = func_0x03fe0150(0x200);
    plVar7[1] = lVar3;
    *_DAT_04192420 = *param_1;
    _DAT_04192420 = (undefined8 *)_DAT_04192438[1];
    _DAT_04192430 = _DAT_04192420 + 0x40;
    _DAT_04192428 = _DAT_04192420;
    _DAT_04192438 = _DAT_04192438 + 1;
  }
  else {
    *_DAT_04192420 = *param_1;
    _DAT_04192420 = _DAT_04192420 + 1;
  }
  lVar3 = 8;
  puVar4 = param_1;
SUB_03fe01a0:
  (*(code *)PTR__ZdlPvm_0416b740)(puVar4,lVar3);
  return;
}

