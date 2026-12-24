
void FUN_0212c7a0(long param_1,uint param_2)

{
  uint uVar1;
  ulong uVar2;
  long lVar3;
  byte bVar4;
  byte bVar5;
  ulong uVar6;
  
  uVar1 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 2 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar4 = (byte)(param_2 >> 7) & 0xf;
  if ((param_2 >> 7 & 1) == 0) {
    *(ushort *)
     ((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x3860 + (ulong)(byte)(bVar4 >> 1 ^ 7) * 2) =
         CONCAT11(*(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 & 0xfff)),
                  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 1 & 0xfff)));
    return;
  }
  bVar5 = 0xe;
  if (bVar4 < 0xe) {
    bVar5 = bVar4;
  }
  if (bVar4 < (byte)(bVar5 + 2)) {
    uVar2 = (ulong)(param_2 >> 7 & 0xf);
    uVar6 = 0xe;
    if (uVar2 < 0xe) {
      uVar6 = uVar2;
    }
    lVar3 = -uVar2;
    do {
      *(undefined1 *)((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x386f + lVar3) =
           *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 & 0xfff));
      uVar1 = uVar1 + 1;
      lVar3 = lVar3 + -1;
    } while (-2 - uVar6 != lVar3);
  }
  return;
}

