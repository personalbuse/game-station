
ulong FUN_01e811d0(long param_1,uint param_2)

{
  code *pcVar1;
  ulong uVar2;
  uint uVar3;
  
  if (*(char *)(param_1 + 0x86f8) == '\0') {
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  }
  uVar3 = param_2 >> 2 & 0x3fff;
  if (uVar3 == 4) {
    uVar3 = *(uint *)(param_1 + 0x3030) & 0x7f80;
    if ((*(int *)(param_1 + 0x870c) == 1) && (*(uint *)(param_1 + 0x8710) == uVar3)) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
    }
    *(undefined4 *)(param_1 + 0x870c) = 1;
    *(uint *)(param_1 + 0x8710) = uVar3;
    return (ulong)*(uint *)(param_1 + 0x3030);
  }
  if (uVar3 == 7) {
    uVar3 = *(uint *)(param_1 + 0x303c);
    if (uVar3 == 1) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
    }
    *(undefined4 *)(param_1 + 0x303c) = 1;
    return (ulong)uVar3;
  }
  if (uVar3 < 8) {
    return (ulong)*(uint *)(param_1 + 0x3020 + (ulong)uVar3 * 4);
  }
  (*(code *)PTR_DAT_0415a238)((ulong)uVar3,8,&UNK_04004200);
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

