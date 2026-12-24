
ulong FUN_01e81bd0(long param_1,uint param_2)

{
  code *pcVar1;
  ulong uVar2;
  long lVar3;
  uint uVar4;
  
  lVar3 = *(long *)(param_1 + 0x4a920) + 0x14;
  *(long *)(param_1 + 0x4a920) = lVar3;
  uVar4 = param_2 >> 2 & 0x3fff;
  if (uVar4 == 3) {
    uVar2 = 0x14;
    if (*(char *)(param_1 + 0x4b628) == '\0') {
      *(ulong *)(param_1 + 0x4a920) = (*(ulong *)(param_1 + 0x48db0) >> 1) + lVar3;
      *(undefined1 *)(param_1 + 0x4b628) = 1;
    }
  }
  else {
    uVar2 = 0x63634;
    if (uVar4 != 4) {
      if (uVar4 < 8) {
        return (ulong)*(uint *)(param_1 + 0x4b608 + (ulong)uVar4 * 4);
      }
      (*(code *)PTR_DAT_0415a238)((ulong)uVar4,8,&UNK_04004278);
      pcVar1 = (code *)swi(3);
      uVar2 = (*pcVar1)();
      return uVar2;
    }
  }
  return uVar2;
}

