
ulong FUN_01e81b10(long param_1,uint param_2)

{
  code *pcVar1;
  ulong uVar2;
  uint uVar3;
  ulong uVar4;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  uVar3 = param_2 >> 2 & 0x3fff;
  uVar4 = (ulong)uVar3;
  uVar2 = 0x7f;
  if (1 < uVar3 - 2) {
    if (uVar4 != 0) {
      if (uVar3 == 1) {
        return (ulong)(*(uint *)(param_1 + 0x4b5d4) & 0xfffffffe);
      }
      if (uVar3 < 0xe) {
        return (ulong)*(uint *)(param_1 + 0x4b5d0 + uVar4 * 4);
      }
      (*(code *)PTR_DAT_0415a238)(uVar4,0xe,&UNK_04004248);
      pcVar1 = (code *)swi(3);
      uVar2 = (*pcVar1)();
      return uVar2;
    }
    uVar2 = (ulong)(*(uint *)(param_1 + 0x4b5d0) & 0xfffffe);
  }
  return uVar2;
}

