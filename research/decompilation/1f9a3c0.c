
void FUN_0209a3c0(long param_1)

{
  code *pcVar1;
  long lVar2;
  undefined8 uStack_58;
  undefined4 uStack_50;
  undefined4 uStack_48;
  undefined2 uStack_40;
  undefined2 uStack_3c;
  undefined2 uStack_38;
  undefined2 uStack_34;
  undefined1 uStack_30;
  undefined1 uStack_24;
  undefined1 uStack_22;
  undefined1 uStack_20;
  undefined1 uStack_1e;
  
  if (*(long *)(param_1 + 0x4b3c8) == 0) {
    if (*(ulong *)(param_1 + 0x4b3b8) < 0x4000000) {
      func_0x02004500(param_1 + 0x4b3b8,0,0x4000000,1,1);
      lVar2 = *(long *)(param_1 + 0x4b3c8);
    }
    else {
      lVar2 = 0;
    }
    (*(code *)PTR_memset_0415a700)(*(long *)(param_1 + 0x4b3c0) + lVar2,0,0x4000000);
    *(long *)(param_1 + 0x4b3c8) = lVar2 + 0x4000000;
    uStack_40 = 0;
    uStack_58 = (ulong)uStack_58._4_4_ << 0x20;
    uStack_50 = 0;
    uStack_1e = 0xff;
    uStack_3c = 0;
    uStack_24 = 0;
    uStack_22 = 0;
    uStack_38 = 0;
    uStack_34 = 0;
    uStack_20 = 0;
    uStack_48 = 0;
    uStack_30 = 0;
    uStack_58 = func_0x02255040(param_1 + 0x4b3b8,0,&uStack_58);
    if (uStack_58 != 0) {
      (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&uStack_58,&UNK_04018378,&UNK_04018a70);
                    /* WARNING: Does not return */
      pcVar1 = (code *)invalidInstructionException();
      (*pcVar1)();
    }
  }
  return;
}

