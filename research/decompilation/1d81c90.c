
ulong FUN_01e81c90(long param_1,uint param_2)

{
  code *pcVar1;
  ulong uVar2;
  uint uVar3;
  
  if (*(char *)(param_1 + 0x86f8) == '\0') {
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  }
  uVar3 = param_2 >> 2 & 0x3fff;
  if (uVar3 != 2) {
    if (uVar3 == 3) {
      uVar2 = (ulong)*(uint *)(param_1 + 0x4b59c);
      uVar3 = *(uint *)(param_1 + 0x4b59c) & 0x60;
      if (uVar3 == *(uint *)(param_1 + 0x4b5c0) && uVar3 != 0) {
        *(undefined1 *)(param_1 + 0x86f9) = 1;
      }
      *(uint *)(param_1 + 0x4b5c0) = uVar3;
    }
    else {
      uVar2 = 0xffffff;
      if (uVar3 != 4) {
        if (uVar3 < 8) {
          return (ulong)*(uint *)(param_1 + 0x4b590 + (ulong)uVar3 * 4);
        }
        (*(code *)PTR_DAT_0415a238)((ulong)uVar3,8,&UNK_040042a8);
        pcVar1 = (code *)swi(3);
        uVar2 = (*pcVar1)();
        return uVar2;
      }
    }
    return uVar2;
  }
  if (*(char *)(param_1 + 0x4b5c4) != '\0') {
    *(undefined1 *)(param_1 + 0x86f9) = 1;
  }
  return (ulong)*(uint *)(param_1 + 0x4b598);
}

