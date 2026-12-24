
void FUN_0212c190(long param_1,uint param_2)

{
  undefined8 *puVar1;
  ulong *puVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  uint uVar5;
  ulong uVar6;
  long lVar7;
  uint uVar8;
  ulong uVar9;
  byte bVar10;
  ulong uVar11;
  byte bVar12;
  
  uVar8 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 8 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar5 = param_2 >> 7;
  if ((uVar5 & 7) != 0) {
    bVar10 = (byte)uVar5 & 0xf;
    bVar12 = 8;
    if (bVar10 < 8) {
      bVar12 = bVar10;
    }
    if (bVar10 < (byte)(bVar12 + 8)) {
      uVar6 = (ulong)(uVar5 & 0xf);
      uVar9 = 8;
      if (uVar6 < 8) {
        uVar9 = uVar6;
      }
      lVar7 = -uVar6;
      do {
        *(undefined1 *)((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x386f + lVar7) =
             *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar8 & 0xfff));
        uVar8 = uVar8 + 1;
        lVar7 = lVar7 + -1;
      } while (-8 - uVar9 != lVar7);
    }
    return;
  }
  uVar8 = uVar8 & 0xfff;
  if (uVar8 < 0xff9) {
    uVar4 = *(undefined8 *)(param_1 + 0x1020 + (ulong)uVar8);
    uVar9 = CONCAT17((char)uVar4,
                     CONCAT16((char)((ulong)uVar4 >> 8),
                              CONCAT15((char)((ulong)uVar4 >> 0x10),
                                       CONCAT14((char)((ulong)uVar4 >> 0x18),
                                                CONCAT13((char)((ulong)uVar4 >> 0x20),
                                                         CONCAT12((char)((ulong)uVar4 >> 0x28),
                                                                  CONCAT11((char)((ulong)uVar4 >>
                                                                                 0x30),
                                                                           (char)((ulong)uVar4 >>
                                                                                 0x38))))))));
  }
  else {
    uVar9 = (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 7 & 0xfff)) |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 6 & 0xfff)) << 8 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 5 & 0xfff)) << 0x10 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 4 & 0xfff)) << 0x18 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 3 & 0xfff)) << 0x20 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 2 & 0xfff)) << 0x28 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)(uVar8 + 1 & 0xfff)) << 0x30 |
            (ulong)*(byte *)(param_1 + 0x1020 + (ulong)uVar8) << 0x38;
  }
  uVar11 = (ulong)(param_2 >> 0xc & 0x1f0);
  puVar1 = (undefined8 *)(param_1 + 0x3860 + uVar11);
  uVar6 = puVar1[1];
  if ((uVar5 & 8) != 0) {
    puVar2 = (ulong *)(param_1 + 0x3860 + uVar11);
    *puVar2 = uVar9;
    puVar2[1] = uVar6;
    return;
  }
  puVar3 = (undefined8 *)(param_1 + 0x3860 + uVar11);
  *puVar3 = *puVar1;
  puVar3[1] = uVar9;
  return;
}

