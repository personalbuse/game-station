
void FUN_02099810(long param_1,ulong param_2,short param_3,byte param_4)

{
  long lVar1;
  code *pcVar2;
  
  if (param_3 == -0x4000) {
    if (*(long *)(param_1 + 0xd30) == -1) {
      if (3 < param_2) {
        (*(code *)PTR_DAT_0415a238)(param_2,4,&UNK_04003de0);
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    else {
      if (*(ulong *)(param_1 + 0xff8) != param_2) {
        return;
      }
      param_2 = 0;
    }
    lVar1 = *(long *)(param_1 + 0x4b4c0 + param_2 * 0x28);
    if (lVar1 != 0) {
      (*(code *)PTR_DAT_0415f460)(lVar1,-(ushort)(param_4 & 1));
      return;
    }
    lVar1 = *(long *)(param_1 + 0x4b4c8 + param_2 * 0x28);
    if (lVar1 != 0) {
      (*(code *)PTR_DAT_0415f468)(lVar1,-(ushort)(param_4 & 1));
      return;
    }
  }
  return;
}

