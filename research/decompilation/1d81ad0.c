
ulong FUN_01e81ad0(long param_1,uint param_2)

{
  code *pcVar1;
  ulong uVar2;
  uint uVar3;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  uVar3 = param_2 >> 2 & 0x3fff;
  if (uVar3 < 4) {
    return (ulong)*(uint *)(param_1 + 0x4af30 + (ulong)uVar3 * 4);
  }
  (*(code *)PTR_DAT_0415a238)((ulong)uVar3,4,&UNK_04004230);
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

