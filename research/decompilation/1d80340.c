
ulong FUN_01e80340(long param_1,uint param_2)

{
  undefined4 uVar1;
  code *pcVar2;
  ulong uVar3;
  
  uVar3 = (ulong)(param_2 & 0x1fff);
  if (uVar3 < 0x1ffd) {
    uVar1 = *(undefined4 *)(param_1 + 0x1020 + uVar3);
    return (ulong)CONCAT13((char)uVar1,
                           CONCAT12((char)((uint)uVar1 >> 8),
                                    CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18)
                                            )));
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar3,uVar3 + 4,0x2000,&UNK_04004188);
  pcVar2 = (code *)swi(3);
  uVar3 = (*pcVar2)();
  return uVar3;
}

