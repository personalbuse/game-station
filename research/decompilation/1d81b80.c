
void FUN_01e81b80(long param_1,uint param_2,uint param_3,uint param_4)

{
  code *pcVar1;
  uint uVar2;
  ulong uVar3;
  
  uVar2 = param_2 >> 2 & 0x3fff;
  uVar3 = (ulong)uVar2;
  if (uVar2 == 3) {
    *(undefined1 *)(param_1 + 0x4b628) = 0;
  }
  else if (7 < uVar2) {
    (*(code *)PTR_DAT_0415a238)(uVar3,8,&UNK_04004260);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  *(uint *)(param_1 + 0x4b608 + uVar3 * 4) =
       param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x4b608 + uVar3 * 4);
  return;
}

