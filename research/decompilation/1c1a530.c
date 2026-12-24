
void FUN_01d1a530(long param_1)

{
  code *pcVar1;
  char cVar2;
  long lVar3;
  undefined8 uStack_1c;
  undefined4 uStack_14;
  
  func_0x01dcc1b0(0x10);
  *(undefined8 *)(param_1 + 0x4b268) = 0x3ff0000000000000;
  uStack_14 = *(undefined4 *)(param_1 + 0x48770);
  uStack_1c = 0x200008010;
  lVar3 = (*(code *)PTR_DAT_0415d5a0)(0xffffffff,&uStack_1c,0,0);
  *(long *)(param_1 + 0x4b260) = lVar3;
  if (lVar3 == 0) {
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00452dc9,0x3b,&UNK_03ffc8c0);
  }
  else {
    cVar2 = (*(code *)PTR_DAT_0415d598)(*(undefined4 *)(param_1 + 0x4b270),lVar3);
    if (cVar2 != '\0') {
      (*(code *)PTR_DAT_0415d5a8)(lVar3);
      return;
    }
  }
  (*(code *)PTR_DAT_0415a6f0)(&UNK_00452da8,0x43,&UNK_03ffc8a8);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

