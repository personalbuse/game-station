
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0bc70(ulong param_1,long param_2)

{
  long lVar1;
  
  lVar1 = 0;
  if (param_1 <= _DAT_041d2500) {
    lVar1 = _DAT_041d2500 - param_1;
  }
  _DAT_041d2500 = lVar1 + param_2;
  return;
}

