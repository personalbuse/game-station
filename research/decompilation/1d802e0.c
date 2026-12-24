
void FUN_01e802e0(long param_1,uint param_2,uint param_3,uint param_4)

{
  code *pcVar1;
  uint uVar2;
  
  uVar2 = param_2 >> 2 & 0x3fff;
  if (uVar2 == 1) {
    *(uint *)(param_1 + 0x8704) = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x8704);
    return;
  }
  if (uVar2 == 0) {
    *(uint *)(param_1 + 0x8700) = param_3 & param_4 & 0xffc | ~param_4 & *(uint *)(param_1 + 0x8700)
    ;
    *(undefined1 *)(param_1 + 0x46ec) = 0;
    return;
  }
  (*(code *)PTR_DAT_0415a238)(uVar2,2,&UNK_04004170);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

