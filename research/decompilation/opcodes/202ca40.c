
void FUN_0212ca40(long param_1,uint param_2)

{
  undefined8 *puVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar5 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar7 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar5;
  uVar5 = uVar5 & 7;
  uVar6 = uVar7 & 0xfffffff8;
  uVar8 = param_2 >> 7 & 0xf;
  if ((0x9933U >> uVar8 & 1) != 0) {
    bVar2 = (&UNK_0032e4b0)[uVar8];
    bVar3 = (&UNK_003288d0)[uVar8];
    bVar4 = (&UNK_0032a8b0)[uVar8];
    puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
    uStack_18 = *puVar1;
    uStack_10 = puVar1[1];
    *(char *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_18 + (ulong)((byte)(&UNK_00330a20)[uVar8] & 7) * 2) >> 7);
    *(char *)(param_1 + 0x1020 + (ulong)(uVar5 + uVar6 + 4 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_18 + (ulong)(bVar4 & 7) * 2) >> 7);
    *(char *)(param_1 + 0x1020 + (ulong)(uVar7 + 8 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_18 + (ulong)(bVar3 & 7) * 2) >> 7);
    *(char *)(param_1 + 0x1020 + (ulong)((uVar5 + 0xc & 0xf) + uVar6 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_18 + (ulong)(bVar2 & 7) * 2) >> 7);
    return;
  }
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff)) = 0;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 + uVar6 + 4 & 0xfff)) = 0;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 + 8 & 0xfff)) = 0;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar5 + 0xc & 0xf) + uVar6 & 0xfff)) = 0;
  return;
}

