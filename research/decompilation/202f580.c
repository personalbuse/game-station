
ulong FUN_0212f580(long param_1,uint param_2)

{
  long lVar1;
  undefined4 uVar2;
  code *pcVar3;
  ulong uVar4;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 3000;
  uVar4 = (ulong)(param_2 & 0x7ff);
  if (uVar4 < 0x7c0) {
    if ((param_2 & 0x7ff) < 0x7bd) {
      uVar2 = *(undefined4 *)(uVar4 + param_1 + 0xa0);
      return (ulong)CONCAT13((char)uVar2,
                             CONCAT12((char)((uint)uVar2 >> 8),
                                      CONCAT11((char)((uint)uVar2 >> 0x10),
                                               (char)((uint)uVar2 >> 0x18))));
    }
  }
  else {
    lVar1 = uVar4 - 0x7c0;
    if (uVar4 < 0x7fd) {
      uVar2 = *(undefined4 *)(lVar1 + param_1 + 0x860);
      return (ulong)CONCAT13((char)uVar2,
                             CONCAT12((char)((uint)uVar2 >> 8),
                                      CONCAT11((char)((uint)uVar2 >> 0x10),
                                               (char)((uint)uVar2 >> 0x18))));
    }
    uVar4 = uVar4 - 0x7bc;
    (*(code *)PTR_DAT_0415a1e0)(lVar1,uVar4,0x40,&UNK_0401e480);
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar4,uVar4 + 4,0x7c0,&UNK_0401e498);
  pcVar3 = (code *)swi(3);
  uVar4 = (*pcVar3)();
  return uVar4;
}

