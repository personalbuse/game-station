
void FUN_01eba440(long param_1,ulong param_2)

{
  byte bVar1;
  code *pcVar2;
  int iVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  
  bVar1 = *(byte *)(param_1 + 0x48d88);
  if (*(long *)(param_1 + 0x48b80 + (ulong)((uint)(param_2 >> 0x12) & 0xf8)) < 0) {
    *(undefined1 *)(param_1 + 0x48d88) = 2;
    lVar7 = *(long *)(param_1 + 0x48d80);
    lVar6 = *(long *)(param_1 + 0x48d90);
  }
  else {
    if ((short)param_2 == -1) {
      uVar8 = *(ulong *)(param_1 + 0x48d98);
      uVar4 = uVar8 >> 0x10;
      if (0x1fffffff < uVar8) {
        uVar8 = 0x2000;
        (*(code *)PTR_DAT_0415a238)(uVar4,0x2000,&UNK_04005de0);
        if (*(long *)(uVar4 + 0x48b80 + (ulong)((uint)(uVar8 >> 0x12) & 0xf8)) < 0) {
          if ((short)uVar8 == -1) {
            uVar5 = *(ulong *)(uVar4 + 0x48d98) >> 0x10;
            if (0x1fffffff < *(ulong *)(uVar4 + 0x48d98)) {
              (*(code *)PTR_DAT_0415a238)(uVar5,0x2000,&UNK_04005de0);
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            iVar3 = (**(code **)(uVar4 + 0x18720 + uVar5 * 8))();
            if (iVar3 == 0) {
              *(undefined8 *)(uVar4 + 0x4a920) = *(undefined8 *)(uVar4 + 0x48db8);
            }
          }
          *(undefined1 *)(uVar4 + 0x48d88) = 1;
          lVar6 = *(long *)(uVar4 + 0x48d90);
          *(long *)(uVar4 + 0x48d80) = lVar6 + (long)(short)uVar8 * 4 + 4;
        }
        else {
          *(undefined1 *)(uVar4 + 0x48d88) = 2;
          lVar6 = *(long *)(uVar4 + 0x48d90);
        }
        *(long *)(uVar4 + 0x48c78) = lVar6 + 8;
        return;
      }
      iVar3 = (**(code **)(param_1 + 0x18720 + uVar4 * 8))(param_1,uVar8 + 4,4);
      if (iVar3 == 0) {
        *(undefined8 *)(param_1 + 0x4a920) = *(undefined8 *)(param_1 + 0x48db8);
      }
    }
    *(undefined1 *)(param_1 + 0x48d88) = 1;
    lVar6 = *(long *)(param_1 + 0x48d90);
    lVar7 = lVar6 + (long)(short)param_2 * 4 + 4;
    *(long *)(param_1 + 0x48d80) = lVar7;
  }
  lVar6 = lVar6 + 8;
  if ((0x118U >> (bVar1 & 0x1f) & 1) != 0) {
    lVar6 = lVar7 + 4;
  }
  *(long *)(param_1 + 0x48c78) = lVar6;
  return;
}

