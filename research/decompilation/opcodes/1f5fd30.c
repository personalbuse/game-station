
void FUN_0205fd30(long param_1,uint param_2)

{
  undefined8 *puVar1;
  uint uVar2;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar2 = param_2 >> 7;
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(uVar2 & 0x1f0));
  uStack_18 = *puVar1;
  uStack_10 = puVar1[1];
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) =
       (int)(short)((ushort)*(byte *)((long)&uStack_18 + ((ulong)(uVar2 & 0xf) ^ 0xf)) << 8) |
       (uint)*(byte *)((long)&uStack_18 + (ulong)((byte)(0xe - (char)uVar2) & 0xf));
  return;
}

