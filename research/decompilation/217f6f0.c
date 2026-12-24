
void FUN_0227f6f0(long param_1,ushort param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  code *pcVar2;
  ulong uVar3;
  uint uVar4;
  undefined8 *puStack_38;
  undefined *puStack_30;
  int aiStack_28 [2];
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  undefined8 uStack_8;
  
  uVar3 = (ulong)param_2;
  if (uVar3 == 0x14) {
    uVar3 = (ulong)(param_4 & param_3) + 0x20;
    if (uVar3 <= *(ulong *)(param_1 + 0x960)) {
      (*(code *)PTR_DAT_0415aa20)
                (aiStack_28,*(long *)(param_1 + 0x958) + 0x20,(ulong)(param_4 & param_3));
      if (aiStack_28[0] != 1) {
        uStack_10 = uStack_20;
        uStack_8 = uStack_18;
        puStack_38 = &uStack_10;
        puStack_30 = &UNK_02154870;
        (*(code *)PTR_DAT_0415f3a8)(&UNK_0037f354,&puStack_38);
      }
      return;
    }
    uVar3 = (*(code *)PTR_DAT_0415a1e0)(0x20,uVar3,*(ulong *)(param_1 + 0x960),&UNK_04028840);
  }
  else if (uVar3 + 4 <= *(ulong *)(param_1 + 0x960)) {
    uVar1 = *(undefined4 *)(*(long *)(param_1 + 0x958) + uVar3);
    uVar4 = param_3 & param_4 |
            ~param_4 &
            CONCAT13((char)uVar1,
                     CONCAT12((char)((uint)uVar1 >> 8),
                              CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
    *(uint *)(*(long *)(param_1 + 0x958) + uVar3) =
         CONCAT13((char)uVar4,
                  CONCAT12((char)(uVar4 >> 8),CONCAT11((char)(uVar4 >> 0x10),(char)(uVar4 >> 0x18)))
                 );
    return;
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar3);
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

