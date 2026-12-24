
ulong FUN_0209ab40(long param_1,ulong param_2)

{
  code *pcVar1;
  ulong uVar2;
  uint uVar3;
  ulong uStack_30;
  ulong uStack_28;
  ulong *puStack_20;
  undefined *puStack_18;
  ulong *puStack_10;
  undefined *puStack_8;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  uVar2 = 0;
  if (*(char *)(param_1 + 0xa1c) == '\0') {
    uVar3 = (uint)(param_2 >> 2) & 0x3fff;
    uStack_28 = (ulong)uVar3;
    if (uVar3 < 3) {
      return (ulong)*(uint *)(param_1 + 0x9b8 + uStack_28 * 4);
    }
    uVar2 = 0x53437632;
    if (uVar3 != 3) {
      puStack_20 = &uStack_28;
      puStack_18 = PTR_DAT_0415a248;
      puStack_10 = &uStack_30;
      puStack_8 = PTR_DAT_0415b588;
      uStack_30 = param_2;
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f909,&puStack_20,&UNK_04018ab8);
      pcVar1 = (code *)swi(3);
      uVar2 = (*pcVar1)();
      return uVar2;
    }
  }
  return uVar2;
}

