
void FUN_0205fd90(long param_1,uint param_2)

{
  undefined4 uVar1;
  byte bVar2;
  uint uVar3;
  
  uVar3 = param_2 >> 7;
  bVar2 = (byte)uVar3 & 0xf;
  uVar1 = *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c));
  *(char *)(((ulong)(uVar3 & 0xf) ^ 0xf) + 0x3860 + param_1 + (ulong)(uVar3 & 0x1f0)) =
       (char)((uint)uVar1 >> 8);
  if (bVar2 != 0xf) {
    *(char *)((((ulong)(uVar3 & 0x1f0) + param_1) - (ulong)(byte)(bVar2 + 1)) + 0x386f) =
         (char)uVar1;
  }
  return;
}

