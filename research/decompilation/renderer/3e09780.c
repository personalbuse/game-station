
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_03f09780(void)

{
  undefined8 uVar1;
  long lVar2;
  
  if (_DAT_04192420 == _DAT_04192400) {
    return 0;
  }
  uVar1 = *_DAT_04192400;
  if (_DAT_04192400 != (undefined8 *)(_DAT_04192410 + -8)) {
    _DAT_04192400 = _DAT_04192400 + 1;
    return uVar1;
  }
  func_0x03fe01a0(_DAT_04192408,0x200);
  lVar2 = _DAT_04192418;
  _DAT_04192418 = _DAT_04192418 + 8;
  _DAT_04192408 = *(long *)(lVar2 + 8);
  _DAT_04192410 = _DAT_04192408 + 0x200;
  _DAT_04192400 = (undefined8 *)_DAT_04192408;
  return uVar1;
}

