
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0a660(uint param_1,undefined4 param_2)

{
  long *plVar1;
  long lVar2;
  undefined4 uStack_14;
  undefined4 uStack_10;
  uint uStack_c;
  
  lVar2 = _DAT_041924c8;
  *(undefined4 *)(_DAT_041924c8 + 0x56bb8 + (ulong)param_1 * 4) = param_2;
  plVar1 = *(long **)(lVar2 + 0x58200);
  if (plVar1 != (long *)0x0) {
    if (*plVar1 != 0) {
      uStack_14 = 3;
      uStack_10 = param_2;
      uStack_c = param_1;
      func_0x03fe02c0(&uStack_14,4,1);
      func_0x03fe02c0(&uStack_c,4,1,*plVar1);
      func_0x03fe02c0(&uStack_10,4,1,*plVar1);
    }
  }
  return;
}

