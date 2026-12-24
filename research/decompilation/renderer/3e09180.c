
void FUN_03f09180(undefined8 param_1,ulong param_2)

{
  int *piVar1;
  long *plVar2;
  undefined8 uVar3;
  
  plVar2 = (long *)func_0x03fe0150(0x30);
  *plVar2 = (long)(plVar2 + 2);
  plVar2[1] = 0;
  *(undefined1 *)(plVar2 + 2) = 0;
  plVar2[5] = 0;
  uVar3 = func_0x03fdfc60(param_1);
  _ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE10_M_replaceEmmPKcm(plVar2,0,0,param_1,uVar3)
  ;
  plVar2[4] = param_2 & 0xffffffff;
  piVar1 = (int *)plVar2[5];
  if (piVar1 != (int *)0x0) {
    LOCK();
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      func_0x03f64ee0(*(long *)(piVar1 + 6) + 0x1720);
    }
  }
  plVar2[5] = 0;
                    /* WARNING: Could not recover jumptable at 0x03a35db0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*pcRam0000000004174060)(&UNK_03f0b7d0,plVar2,0);
  return;
}

