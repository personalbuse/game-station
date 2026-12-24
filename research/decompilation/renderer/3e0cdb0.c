
void FUN_03f0cdb0(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  
  if (DAT_041924b8 == '\x01') {
    puVar1 = (undefined4 *)func_0x03fe0150(8);
    *puVar1 = param_1;
    puVar1[1] = param_2;
                    /* WARNING: Could not recover jumptable at 0x03a35db0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*pcRam0000000004174060)(&UNK_03f0cdf0,puVar1,0);
    return;
  }
  return;
}

