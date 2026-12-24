
void FUN_01ebc720(long param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(param_1 + 0xa30);
  *(undefined8 *)(param_1 + 0xa30) = 0xffffffffffffffff;
                    /* WARNING: Could not recover jumptable at 0x01ebc751. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_00685184 + *(int *)(&UNK_00685184 + (lVar1 + 1) * 4)))();
  return;
}

