
void FUN_01e82070(long param_1,uint param_2,uint param_3,uint param_4)

{
  code *pcVar1;
  uint uVar2;
  ulong uVar3;
  
  uVar2 = param_2 >> 2 & 0x3fff;
  uVar3 = (ulong)uVar2;
  if (uVar2 < 4) {
    *(uint *)(param_1 + 0x4b5b0 + uVar3 * 4) =
         param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x4b5b0 + uVar3 * 4);
    return;
  }
  (*(code *)PTR_DAT_0415a238)(uVar3,4,&UNK_040042f0);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

