
void FUN_0212bf00(long param_1,uint param_2)

{
  undefined2 uVar1;
  short sVar2;
  uint uVar3;
  
  uVar3 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) + param_2 & 0xfff;
  if (uVar3 == 0xfff) {
    sVar2 = CONCAT11(*(undefined1 *)(param_1 + 0x201f),*(undefined1 *)(param_1 + 0x1020));
  }
  else {
    uVar1 = *(undefined2 *)(param_1 + 0x1020 + (ulong)uVar3);
    sVar2 = CONCAT11((char)uVar1,(char)((ushort)uVar1 >> 8));
  }
  *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) = (int)sVar2;
  return;
}

