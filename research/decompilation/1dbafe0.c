
ulong FUN_01ebafe0(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  ulong uVar3;
  uint uVar5;
  long lVar4;
  
  uVar5 = param_2 >> 2 & 0x3fff;
  if (uVar5 == 1) {
    uVar1 = *(ulong *)(param_1 + 0x48748);
    uVar3 = 0;
    if ((uVar1 != 0) && (*(char *)(param_1 + 0x499f0) != '\0')) {
      lVar4 = 0;
      if (*(ulong *)(param_1 + 0x4a920) <= *(ulong *)(param_1 + 0x499e8)) {
        lVar4 = *(ulong *)(param_1 + 0x499e8) - *(ulong *)(param_1 + 0x4a920);
      }
      uVar3 = lVar4 * *(long *)(param_1 + 0x48740);
      if ((uVar3 | uVar1) >> 0x20 == 0) {
        uVar3 = (uVar3 & 0xffffffff) / (uVar1 & 0xffffffff);
      }
      else {
        uVar3 = uVar3 / uVar1;
      }
      uVar3 = uVar3 & 0xfffffffffffffff8;
    }
    if (uVar3 < *(ulong *)(param_1 + 0x48768)) {
      func_0x01d19dc0(param_1,(*(long *)(param_1 + 0x48740) - *(ulong *)(param_1 + 0x48768)) +
                              *(long *)(param_1 + 0x48738));
      *(ulong *)(param_1 + 0x48768) = uVar3;
    }
  }
  else {
    if (5 < uVar5) {
      (*(code *)PTR_DAT_0415a238)((ulong)uVar5,6,&UNK_04005e58);
      pcVar2 = (code *)swi(3);
      uVar3 = (*pcVar2)();
      return uVar3;
    }
    uVar3 = (ulong)*(uint *)(param_1 + 0x48720 + (ulong)uVar5 * 4);
  }
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
  return uVar3;
}

