
ulong FUN_01f53c50(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  ulong uVar3;
  uint uVar4;
  ulong uVar5;
  ulong uVar6;
  
  uVar4 = param_2 >> 2 & 0x3fff;
  if (uVar4 == 4) {
    uVar5 = *(ulong *)(param_1 + 0x4af80);
    if (uVar5 == 0) {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
      return 0;
    }
    uVar1 = *(ulong *)(param_1 + 0x4af88);
    if (uVar1 != 0) {
      uVar6 = *(ulong *)(param_1 + 0x49a08) - *(ulong *)(param_1 + 0x4a920);
      if (*(ulong *)(param_1 + 0x49a08) < *(ulong *)(param_1 + 0x4a920)) {
        uVar6 = 0;
      }
      uVar3 = uVar1 - uVar6;
      if (uVar1 < uVar6) {
        uVar3 = 0;
      }
      uVar3 = uVar3 * uVar5;
      uVar6 = *(ulong *)(param_1 + 0x4af90) & uVar5;
      if ((uVar3 | uVar1) >> 0x20 == 0) {
        uVar3 = (uVar3 & 0xffffffff) / (uVar1 & 0xffffffff);
      }
      else {
        uVar3 = uVar3 / uVar1;
      }
      uVar5 = uVar5 + ~uVar6;
      if (uVar3 < uVar5) {
        uVar5 = uVar3;
      }
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
      return (ulong)((uint)uVar6 | (uint)uVar5 & 0xfffffffe);
    }
  }
  else {
    if (uVar4 < 0xe) {
      uVar4 = *(uint *)(param_1 + 0x4af40 + (ulong)uVar4 * 4);
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
      return (ulong)uVar4;
    }
    (*(code *)PTR_DAT_0415a238)((ulong)uVar4,0xe,&UNK_0400d230);
  }
  (*(code *)PTR_DAT_0415c2b0)(&UNK_0400d1a0);
  pcVar2 = (code *)swi(3);
  uVar5 = (*pcVar2)();
  return uVar5;
}

