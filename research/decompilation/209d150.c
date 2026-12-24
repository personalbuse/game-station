
void FUN_0219d150(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  code *pcVar1;
  long lStack_58;
  undefined1 *puStack_50;
  long lStack_48;
  undefined8 uStack_40;
  long lStack_38;
  undefined1 *puStack_30;
  long lStack_28;
  undefined8 uStack_20;
  
  (*(code *)PTR_DAT_0415b358)(&lStack_58,param_1,param_2);
  if (lStack_58 != -1) {
    lStack_38 = lStack_58;
    puStack_30 = puStack_50;
    lStack_28 = lStack_48;
    uStack_20 = uStack_40;
    (*(code *)PTR_DAT_0415a318)(&UNK_00c8fd31,0x2b,&lStack_38,&UNK_040242e8,&UNK_04024cc0);
                    /* WARNING: Does not return */
    pcVar1 = (code *)invalidInstructionException();
    (*pcVar1)();
  }
  (*(code *)PTR_DAT_0415f968)(puStack_50,param_3);
  *puStack_50 = 0;
  if (lStack_48 != 0) {
    (*(code *)PTR_DAT_0415a198)(puStack_50);
    return;
  }
  return;
}

