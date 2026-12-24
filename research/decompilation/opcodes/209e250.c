
void FUN_0219e250(long param_1,uint param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  uint uVar3;
  undefined1 auVar4 [16];
  
  uVar3 = param_2 >> 0x15 & 0xf;
  if (uVar3 == 10) {
    uVar2 = *(undefined8 *)(param_1 + 0x46b8);
    puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0));
    *puVar1 = *(undefined8 *)(param_1 + 0x46b0);
    puVar1[1] = uVar2;
    return;
  }
  if (uVar3 != 9) {
    auVar4._0_12_ = ZEXT812(0);
    auVar4._12_4_ = 0;
    if (uVar3 == 8) {
      auVar4 = *(undefined1 (*) [16])(param_1 + 0x46d0);
    }
    *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar4;
    return;
  }
  uVar2 = *(undefined8 *)(param_1 + 0x46c8);
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0));
  *puVar1 = *(undefined8 *)(param_1 + 0x46c0);
  puVar1[1] = uVar2;
  return;
}

