
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0a4b0(void)

{
  int *piVar1;
  long lVar2;
  undefined1 auStack_58 [16];
  undefined1 auStack_48 [32];
  undefined1 auStack_28 [32];
  
  DAT_041924b8 = 0;
  _DAT_041d2530 = 0;
  _DAT_041d2538 = 0;
  auStack_48 = ZEXT1232(ZEXT812(0));
  auStack_28 = auStack_48;
  func_0x03f19900(auStack_58);
  func_0x03f0f020(auStack_58);
  func_0x03f0e470(auStack_58);
  piVar1 = _DAT_041923a8;
  if (_DAT_041923a8 != (int *)0x0) {
    LOCK();
    *_DAT_041923a8 = *_DAT_041923a8 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      func_0x03f64ee0(*(long *)(piVar1 + 6) + 0x1720);
    }
  }
  piVar1 = _DAT_041923b0;
  _DAT_041923a8 = (int *)0x0;
  if (_DAT_041923b0 != (int *)0x0) {
    LOCK();
    *_DAT_041923b0 = *_DAT_041923b0 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      func_0x03f64ee0(*(long *)(piVar1 + 6) + 0x1720);
    }
  }
  piVar1 = _DAT_041923e8;
  _DAT_041923b0 = (int *)0x0;
  if (_DAT_041923e8 != (int *)0x0) {
    LOCK();
    *_DAT_041923e8 = *_DAT_041923e8 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      func_0x03f64ee0(*(long *)(piVar1 + 6) + 0x1720);
    }
  }
  _DAT_041923e8 = (int *)0x0;
  if (_DAT_04192458 != 0) {
    func_0x039a82e0();
    _DAT_04192458 = 0;
  }
  if (_DAT_04192468 != 0) {
    func_0x039a82e0();
    _DAT_04192468 = 0;
  }
  lVar2 = _DAT_041924c8;
  if (_DAT_041924c8 != 0) {
    func_0x03f92a00(_DAT_041924c8);
    func_0x03fe01a0(lVar2,0x58210);
    _DAT_041924c8 = 0;
  }
  lVar2 = _DAT_041924c0;
  if (_DAT_041924c0 != 0) {
    func_0x03f250a0(_DAT_041924c0);
    func_0x03fe01a0(lVar2,0xee8);
    _DAT_041924c0 = 0;
  }
  if (_DAT_04192450 != (long *)0x0) {
    (**(code **)(*_DAT_04192450 + 8))();
    _DAT_04192450 = (long *)0x0;
  }
                    /* WARNING: Could not recover jumptable at 0x03a35c00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*pcRam0000000004173180)(&UNK_03f08c80,0);
  return;
}

