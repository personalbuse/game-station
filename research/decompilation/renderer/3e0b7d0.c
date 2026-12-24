
/* WARNING: Possible PIC construction at 0x03f0bb80: Changing call to branch */
/* WARNING: Possible PIC construction at 0x03f0b9f3: Changing call to branch */
/* WARNING: Possible PIC construction at 0x03f0bc3f: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x03f0b9f8) */
/* WARNING: Removing unreachable block (ram,0x03f0bc44) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0b7d0(long *param_1)

{
  int *piVar1;
  long *plVar2;
  long *plVar3;
  undefined8 uVar4;
  long *plVar5;
  long *plVar6;
  long lVar7;
  long *unaff_R13;
  long *plVar8;
  long lVar9;
  undefined1 *puVar10;
  long *plStack_48;
  
  plVar5 = _DAT_04192370;
  plVar2 = _DAT_04192368;
  plVar6 = _DAT_04192348;
  plVar8 = _DAT_04192340;
  if (_DAT_04192370 == _DAT_04192380 + -6) {
    unaff_R13 = (long *)((long)_DAT_04192388 - (long)_DAT_04192368);
    lVar7 = (long)unaff_R13 >> 3;
    if ((_DAT_04192360 - _DAT_04192350 >> 4) * -0x5555555555555555 +
        (lVar7 + -1 + (ulong)(_DAT_04192388 == (long *)0x0)) * 10 +
        ((long)_DAT_04192370 - (long)_DAT_04192378 >> 4) * -0x5555555555555555 == 0x555555555555555)
    {
      func_0x03fe0180(&UNK_0039dd48);
LAB_03f0bc07:
      func_0x03fe0180(&UNK_0034f42f);
LAB_03f0bc13:
      uVar4 = func_0x03fe0180(&UNK_0034f42f);
      uVar4 = func_0x03f0e460(uVar4);
      func_0x03fe0210(uVar4);
      param_1 = (long *)_DAT_04192388[1];
      lVar7 = 0x1e0;
      goto SUB_03fe01a0;
    }
    plVar5 = _DAT_04192348;
    if ((ulong)((long)_DAT_04192348 - ((long)_DAT_04192388 - (long)_DAT_04192340 >> 3)) < 2) {
      plVar3 = (long *)(lVar7 + 2);
      if ((long *)(lVar7 * 2 + 4) < _DAT_04192348) {
        plVar5 = (long *)((long)_DAT_04192348 - (long)plVar3 & 0xfffffffffffffffe);
        plVar8 = (long *)((long)_DAT_04192340 + (long)plVar5 * 4);
        if (plVar8 < _DAT_04192368) {
          lVar9 = (long)_DAT_04192388 + (8 - (long)_DAT_04192368);
          plVar6 = plVar8;
          if (lVar9 < 9) {
            if (lVar9 == 8) {
              *plVar8 = *_DAT_04192368;
            }
          }
          else {
LAB_03f0ba2c:
            func_0x03fdfbc0(plVar6,_DAT_04192368,lVar9);
          }
        }
        else {
          lVar9 = (long)_DAT_04192388 + (8 - (long)_DAT_04192368);
          if (1 < lVar9 >> 3) {
            plVar6 = plVar8 + ((lVar7 + 1) - (lVar9 >> 3));
            goto LAB_03f0ba2c;
          }
          if (lVar9 == 8) {
            plVar8[lVar7] = *_DAT_04192368;
          }
        }
        _DAT_04192358 = *plVar8;
        _DAT_04192360 = _DAT_04192358 + 0x1e0;
        _DAT_04192388 = plVar8 + lVar7;
        _DAT_04192378 = (long *)plVar8[lVar7];
        _DAT_04192380 = _DAT_04192378 + 0x3c;
        _DAT_04192368 = plVar8;
        goto LAB_03f0ba80;
      }
      plStack_48 = _DAT_04192368;
      puVar10 = (undefined1 *)((long)_DAT_04192348 * 2 + (ulong)(_DAT_04192348 == (long *)0x0) + 2);
      if ((ulong)puVar10 >> 0x3c != 0) {
LAB_03f0bba5:
        if ((ulong)puVar10 >> 0x3d != 0) {
          func_0x03fe0340();
        }
        goto LAB_03f0bbb0;
      }
      lVar7 = func_0x03fe0150((long)puVar10 * 8);
      plVar3 = (long *)(lVar7 + ((long)puVar10 - (long)plVar3 & 0xfffffffffffffffeU) * 4);
      unaff_R13 = unaff_R13 + 1;
      if ((long)unaff_R13 < 9) goto LAB_03f0bbb5;
      func_0x03fdfbc0(plVar3,plVar2,unaff_R13);
      param_1 = plVar8;
      goto LAB_03f0b9e9;
    }
LAB_03f0ba80:
    plVar8 = _DAT_04192388;
    lVar7 = func_0x03fe0150(0x1e0);
    plVar8[1] = lVar7;
    unaff_R13 = _DAT_04192370;
    plVar3 = _DAT_04192370 + 2;
    *_DAT_04192370 = (long)plVar3;
    puVar10 = (undefined1 *)*param_1;
    plVar8 = (long *)param_1[1];
    if ((long *)0xf < plVar8) {
      if ((long)plVar8 < 0) goto LAB_03f0bc13;
      if ((long)plVar8 + 1 < 0) {
        func_0x03fe0190();
        goto LAB_03f0bba5;
      }
      plVar3 = (long *)func_0x03fe0150();
      *unaff_R13 = (long)plVar3;
      unaff_R13[2] = (long)plVar8;
    }
    if (plVar8 != (long *)0x0) {
      if (plVar8 == (long *)0x1) {
        *(undefined1 *)plVar3 = *puVar10;
      }
      else {
        func_0x03fdfba0(plVar3,puVar10,plVar8);
      }
    }
    unaff_R13[1] = (long)plVar8;
    *(undefined1 *)((long)plVar3 + (long)plVar8) = 0;
    unaff_R13[4] = param_1[4];
    unaff_R13[5] = 0;
    if (unaff_R13 != param_1) {
      piVar1 = (int *)param_1[5];
      unaff_R13[5] = (long)piVar1;
      if (piVar1 != (int *)0x0) {
        LOCK();
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
    }
    _DAT_04192370 = (long *)_DAT_04192388[1];
    _DAT_04192380 = _DAT_04192370 + 0x3c;
    _DAT_04192378 = _DAT_04192370;
    _DAT_04192388 = _DAT_04192388 + 1;
  }
  else {
    plVar3 = _DAT_04192370 + 2;
    *_DAT_04192370 = (long)plVar3;
    puVar10 = (undefined1 *)*param_1;
    plVar8 = (long *)param_1[1];
    if ((long *)0xf < plVar8) {
      if ((long)plVar8 < 0) goto LAB_03f0bc07;
      if (-1 < (long)plVar8 + 1) {
        plVar3 = (long *)func_0x03fe0150();
        *plVar5 = (long)plVar3;
        plVar5[2] = (long)plVar8;
        goto LAB_03f0b832;
      }
LAB_03f0bbb0:
      func_0x03fe0190();
      plVar6 = plVar5;
LAB_03f0bbb5:
      param_1 = plVar8;
      if (unaff_R13 == (long *)0x8) {
        *plVar3 = *plStack_48;
      }
LAB_03f0b9e9:
      lVar7 = (long)plVar6 << 3;
      goto SUB_03fe01a0;
    }
LAB_03f0b832:
    if (plVar8 != (long *)0x0) {
      if (plVar8 == (long *)0x1) {
        *(undefined1 *)plVar3 = *puVar10;
      }
      else {
        func_0x03fdfba0(plVar3,puVar10,plVar8);
      }
    }
    plVar5[1] = (long)plVar8;
    *(undefined1 *)((long)plVar3 + (long)plVar8) = 0;
    plVar5[4] = param_1[4];
    plVar5[5] = 0;
    if (plVar5 != param_1) {
      piVar1 = (int *)param_1[5];
      plVar5[5] = (long)piVar1;
      if (piVar1 != (int *)0x0) {
        LOCK();
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
    }
    _DAT_04192370 = _DAT_04192370 + 6;
  }
  piVar1 = (int *)param_1[5];
  if (piVar1 != (int *)0x0) {
    LOCK();
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      func_0x03f64ee0(*(long *)(piVar1 + 6) + 0x1720);
    }
  }
  if ((long *)*param_1 == param_1 + 2) {
    lVar7 = 0x30;
  }
  else {
    lVar7 = param_1[2] + 1;
    param_1 = (long *)*param_1;
  }
SUB_03fe01a0:
  (*(code *)PTR__ZdlPvm_0416b740)(param_1,lVar7);
  return;
}

