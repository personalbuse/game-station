
void FUN_0212d2e0(long param_1,uint param_2)

{
  undefined8 *puVar1;
  undefined2 uVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  undefined8 uStack_18;
  undefined8 uStack_10;
  byte bVar6;
  
  uVar3 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 2 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar6 = (byte)(param_2 >> 7);
  bVar5 = bVar6 & 0xf;
  uVar4 = uVar3 & 0xfff;
  if (((param_2 >> 7 & 1) == 0) && (uVar4 != 0xfff)) {
    uVar2 = *(undefined2 *)
             ((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x3860 + (ulong)(byte)(bVar5 >> 1 ^ 7) * 2
             );
    *(ushort *)(param_1 + 0x1020 + (ulong)uVar4) = CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8));
    return;
  }
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  uStack_18 = *puVar1;
  uStack_10 = puVar1[1];
  *(undefined1 *)(param_1 + 0x1020 + (ulong)uVar4) =
       *(undefined1 *)((long)&uStack_18 + ((ulong)bVar5 ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar3 + 1 & 0xfff)) =
       *(undefined1 *)((long)&uStack_18 + (ulong)((byte)(0xe - bVar6) & 0xf));
  return;
}

