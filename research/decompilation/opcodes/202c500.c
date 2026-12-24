
void FUN_0212c500(long param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  byte bVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  byte bVar7;
  ulong uVar8;
  
  uVar2 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 4 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar4 = param_2 >> 7;
  bVar3 = (byte)uVar4 & 0xf;
  if ((uVar4 & 3) != 0) {
    bVar7 = 0xc;
    if (bVar3 < 0xc) {
      bVar7 = bVar3;
    }
    if (bVar3 < (byte)(bVar7 + 4)) {
      uVar5 = (ulong)(uVar4 & 0xf);
      uVar8 = 0xc;
      if (uVar5 < 0xc) {
        uVar8 = uVar5;
      }
      lVar6 = -uVar5;
      do {
        *(undefined1 *)((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x386f + lVar6) =
             *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
        uVar2 = uVar2 + 1;
        lVar6 = lVar6 + -1;
      } while (-4 - uVar8 != lVar6);
    }
    return;
  }
  uVar2 = uVar2 & 0xfff;
  if (uVar2 < 0xffd) {
    uVar1 = *(undefined4 *)(param_1 + 0x1020 + (ulong)uVar2);
    uVar2 = CONCAT13((char)uVar1,
                     CONCAT12((char)((uint)uVar1 >> 8),
                              CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
  }
  else {
    uVar2 = (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 3 & 0xfff)) |
            (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 2 & 0xfff)) << 8 |
            (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 1 & 0xfff)) << 0x10 |
            (uint)*(byte *)(param_1 + 0x1020 + (ulong)uVar2) << 0x18;
  }
  *(uint *)(param_1 + (ulong)(param_2 >> 0xc & 0x1f0) + 0x3860 + (ulong)(byte)(bVar3 >> 2 ^ 3) * 4)
       = uVar2;
  return;
}

