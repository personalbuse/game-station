
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f09800(undefined8 param_1,undefined8 param_2)

{
  long lVar1;
  undefined4 uStack_14;
  long lStack_10;
  
  lVar1 = _DAT_041924c8;
  uStack_14 = 0x2000000;
  if (*(char *)(_DAT_041924c8 + 0x581f1) == '\x01') {
    func_0x03f94a80(_DAT_041924c8,param_2,&uStack_14);
  }
  else {
    func_0x03fa7200(_DAT_041924c8 + 0x57fd8,1,&uStack_14);
  }
  lStack_10 = *(long *)(lVar1 + 0x580c0) + 1;
  *(long *)(lVar1 + 0x580c0) = lStack_10;
  uStack_14 = 0x1000000;
  if (*(char *)(lVar1 + 0x581f1) == '\x01') {
    func_0x03f94a80(lVar1);
  }
  else {
    func_0x03fa7200(lVar1 + 0x57fd8,3,&uStack_14);
  }
  func_0x03f94ef0(lVar1,*(undefined8 *)(lVar1 + 0x580c0));
  return;
}

