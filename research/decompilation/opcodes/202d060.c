
void FUN_0212d060(long param_1,uint param_2)

{
  undefined8 *puVar1;
  uint uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  uint uVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  ulong uVar9;
  byte bVar10;
  int iVar11;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar2 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar5 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar2;
  if (((uVar2 | param_2 >> 7) & 0xf) != 0) {
    bVar6 = (byte)(param_2 >> 7) & 0xf;
    bVar10 = (byte)uVar2 & 0xf;
    if (bVar6 < (byte)((bVar6 + 0x10) - bVar10)) {
      puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
      uStack_18 = *puVar1;
      uStack_10 = puVar1[1];
      bVar8 = bVar6;
      for (bVar7 = -(byte)uVar2 & 3; bVar7 != 0; bVar7 = bVar7 - 1) {
        *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 & 0xfff)) =
             *(undefined1 *)((long)&uStack_18 + ((ulong)(bVar8 & 0xf) ^ 0xf));
        uVar5 = uVar5 + 1;
        bVar8 = bVar8 + 1;
      }
      if (2 < (bVar10 ^ 0xf)) {
        bVar7 = 0xc - bVar8;
        iVar11 = 0;
        do {
          *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 + iVar11 & 0xfff)) =
               *(undefined1 *)((long)&uStack_18 + ((ulong)((uint)bVar8 + iVar11 & 0xf) ^ 0xf));
          *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 + iVar11 + 1 & 0xfff)) =
               *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(bVar7 + 2) & 0xf));
          *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 + iVar11 + 2 & 0xfff)) =
               *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(bVar7 + 1) & 0xf));
          *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 + iVar11 + 3 & 0xfff)) =
               *(undefined1 *)((long)&uStack_18 + (ulong)(bVar7 & 0xf));
          iVar11 = iVar11 + 4;
          bVar7 = bVar7 - 4;
        } while ((byte)(((bVar6 - bVar8) - bVar10) + '\x10') != (char)iVar11);
      }
    }
    return;
  }
  uVar9 = (ulong)(param_2 >> 0xc & 0x1f0);
  uVar3 = *(undefined8 *)(param_1 + 0x3860 + uVar9);
  uVar4 = *(undefined8 *)(param_1 + 0x3868 + uVar9);
  *(ulong *)(param_1 + 0x1020 + (ulong)(uVar5 & 0xff0)) =
       CONCAT17((char)uVar4,
                CONCAT16((char)((ulong)uVar4 >> 8),
                         CONCAT15((char)((ulong)uVar4 >> 0x10),
                                  CONCAT14((char)((ulong)uVar4 >> 0x18),
                                           CONCAT13((char)((ulong)uVar4 >> 0x20),
                                                    CONCAT12((char)((ulong)uVar4 >> 0x28),
                                                             CONCAT11((char)((ulong)uVar4 >> 0x30),
                                                                      (char)((ulong)uVar4 >> 0x38)))
                                                   )))));
  *(ulong *)(param_1 + 0x1028 + (ulong)(uVar5 & 0xff0)) =
       CONCAT17((char)uVar3,
                CONCAT16((char)((ulong)uVar3 >> 8),
                         CONCAT15((char)((ulong)uVar3 >> 0x10),
                                  CONCAT14((char)((ulong)uVar3 >> 0x18),
                                           CONCAT13((char)((ulong)uVar3 >> 0x20),
                                                    CONCAT12((char)((ulong)uVar3 >> 0x28),
                                                             CONCAT11((char)((ulong)uVar3 >> 0x30),
                                                                      (char)((ulong)uVar3 >> 0x38)))
                                                   )))));
  return;
}

