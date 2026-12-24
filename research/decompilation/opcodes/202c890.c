
void FUN_0212c890(long param_1,uint param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  uint uVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar3 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 8 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar5 = param_2 >> 7;
  uVar6 = uVar3 & 0xfff;
  uVar7 = param_2 >> 0x10 & 0x1f;
  bVar4 = (byte)uVar5;
  if (((uVar5 & 7) == 0) && (uVar6 < 0xff9)) {
    uVar2 = *(undefined8 *)((ulong)(uVar7 << 4) + param_1 + 0x3860 + (ulong)((uVar5 & 8) == 0) * 8);
    *(ulong *)(param_1 + 0x1020 + (ulong)uVar6) =
         CONCAT17((char)uVar2,
                  CONCAT16((char)((ulong)uVar2 >> 8),
                           CONCAT15((char)((ulong)uVar2 >> 0x10),
                                    CONCAT14((char)((ulong)uVar2 >> 0x18),
                                             CONCAT13((char)((ulong)uVar2 >> 0x20),
                                                      CONCAT12((char)((ulong)uVar2 >> 0x28),
                                                               CONCAT11((char)((ulong)uVar2 >> 0x30)
                                                                        ,(char)((ulong)uVar2 >> 0x38
                                                                               ))))))));
    return;
  }
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(uVar7 << 4));
  uStack_18 = *puVar1;
  uStack_10 = puVar1[1];
  *(undefined1 *)(param_1 + 0x1020 + (ulong)uVar6) =
       *(undefined1 *)((long)&uStack_18 + ((ulong)(bVar4 & 0xf) ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 1 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xe - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 2 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xd - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xc - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 4 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xb - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 5 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(10 - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 6 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(9 - bVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 7 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(8 - bVar4) & 0xf));
  return;
}

