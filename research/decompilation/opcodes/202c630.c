
void FUN_0212c630(long param_1,uint param_2)

{
  uint uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  uint uVar4;
  uint uVar5;
  ulong uVar6;
  undefined1 *puVar7;
  byte bVar8;
  byte bVar9;
  
  uVar1 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar4 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar1;
  uVar5 = param_2 >> 7;
  if (((uVar1 | uVar5) & 0xf) != 0) {
    bVar9 = (byte)uVar5 & 0xf;
    bVar8 = (bVar9 + 0x10) - ((byte)uVar1 & 0xf);
    if (bVar9 < bVar8) {
      bVar9 = 0x10;
      if (bVar8 < 0x10) {
        bVar9 = bVar8;
      }
      uVar6 = (ulong)(uVar5 & 0xf);
      puVar7 = (undefined1 *)(((param_2 >> 0xc & 0x1f0) - uVar6) + param_1 + 0x386f);
      do {
        *puVar7 = *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar4 & 0xfff));
        uVar4 = uVar4 + 1;
        uVar6 = uVar6 + 1;
        puVar7 = puVar7 + -1;
      } while (uVar6 < bVar9);
    }
    return;
  }
  uVar2 = *(undefined8 *)(param_1 + 0x1020 + (ulong)(uVar4 & 0xff0));
  uVar3 = *(undefined8 *)(param_1 + 0x1028 + (ulong)(uVar4 & 0xff0));
  uVar6 = (ulong)(param_2 >> 0xc & 0x1f0);
  *(ulong *)(param_1 + 0x3860 + uVar6) =
       CONCAT17((char)uVar3,
                CONCAT16((char)((ulong)uVar3 >> 8),
                         CONCAT15((char)((ulong)uVar3 >> 0x10),
                                  CONCAT14((char)((ulong)uVar3 >> 0x18),
                                           CONCAT13((char)((ulong)uVar3 >> 0x20),
                                                    CONCAT12((char)((ulong)uVar3 >> 0x28),
                                                             CONCAT11((char)((ulong)uVar3 >> 0x30),
                                                                      (char)((ulong)uVar3 >> 0x38)))
                                                   )))));
  *(ulong *)(param_1 + 0x3868 + uVar6) =
       CONCAT17((char)uVar2,
                CONCAT16((char)((ulong)uVar2 >> 8),
                         CONCAT15((char)((ulong)uVar2 >> 0x10),
                                  CONCAT14((char)((ulong)uVar2 >> 0x18),
                                           CONCAT13((char)((ulong)uVar2 >> 0x20),
                                                    CONCAT12((char)((ulong)uVar2 >> 0x28),
                                                             CONCAT11((char)((ulong)uVar2 >> 0x30),
                                                                      (char)((ulong)uVar2 >> 0x38)))
                                                   )))));
  return;
}

