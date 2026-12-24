
void FUN_0205f950(long param_1,uint param_2)

{
  undefined8 *puVar1;
  uint uVar2;
  uint uVar3;
  char cVar4;
  ulong uVar5;
  uint uVar6;
  undefined8 uStack_38;
  undefined8 uStack_30;
  
  uVar6 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar3 = (uint)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar6 & 0xff8;
  uVar6 = uVar6 & 7;
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  uStack_38 = *puVar1;
  uStack_30 = puVar1[1];
  uVar5 = (ulong)(param_2 >> 7 & 0xf);
  uVar2 = uVar6 | uVar3;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)uVar2) =
       *(undefined1 *)((long)&uStack_38 + (uVar5 ^ 0xf));
  cVar4 = (char)(param_2 >> 7);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 1 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(0xe - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 2 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(0xd - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(0xc - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 4 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(0xb - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 5 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(10 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 6 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(9 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 7 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(8 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 + 8 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (uVar5 ^ 7));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 9 & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(6 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 10 & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(5 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 0xb & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(4 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 0xc & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(3 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 0xd & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(2 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 + 0xe & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)(1 - cVar4) & 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar6 - 1 & 0xf) + uVar3 & 0xfff)) =
       *(undefined1 *)((long)&uStack_38 + (ulong)((byte)-cVar4 & 0xf));
  return;
}

