
void FUN_0212cba0(long param_1,uint param_2)

{
  undefined8 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar3 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 4 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar5 = (byte)(param_2 >> 7);
  uVar4 = uVar3 & 0xfff;
  if (((param_2 >> 7 & 3) == 0) && (uVar4 < 0xffd)) {
    uVar2 = *(undefined4 *)
             ((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x3860 +
             (ulong)(byte)((bVar5 & 0xf) >> 2 ^ 3) * 4);
    *(uint *)(param_1 + 0x1020 + (ulong)uVar4) =
         CONCAT13((char)uVar2,
                  CONCAT12((char)((uint)uVar2 >> 8),
                           CONCAT11((char)((uint)uVar2 >> 0x10),(char)((uint)uVar2 >> 0x18))));
    return;
  }
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  uStack_18 = *puVar1;
  uStack_10 = puVar1[1];
  *(undefined1 *)(param_1 + 0x1020 + (ulong)uVar4) =
       *(undefined1 *)((long)&uStack_18 + ((ulong)(bVar5 & 0xf) ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 1 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xe - bVar5) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 2 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xd - bVar5) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xc - bVar5) & 0xf));
  return;
}

