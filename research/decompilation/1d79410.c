
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01e79410(long *param_1)

{
  code *pcVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  undefined4 *puVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  long lVar8;
  undefined8 *unaff_R15;
  long lStack_a0;
  undefined8 *puStack_98;
  long lStack_90;
  long lStack_88;
  long *plStack_80;
  long lStack_78;
  long lStack_70;
  long lStack_68;
  char acStack_60 [8];
  undefined8 uStack_58;
  undefined8 *puStack_50;
  undefined8 uStack_48;
  undefined8 *puStack_40;
  
  lStack_a0 = 0;
  puStack_98 = (undefined8 *)0x8;
  lStack_90 = 0;
  plStack_80 = param_1;
  func_0x01e78c90(&lStack_78);
  lStack_88 = lStack_70;
  if (lStack_68 != 0) {
    lVar8 = 0;
    do {
      lVar2 = (*(code *)PTR_DAT_0415f490)(*(undefined4 *)(lStack_88 + lVar8));
      if (lVar2 == 0) {
        puVar6 = (undefined8 *)0x12;
        uVar7 = 1;
        puVar4 = (undefined8 *)(*(code *)PTR_DAT_0415a1f8)(0x12,1);
        uVar3 = _UNK_0067d60f;
        if (puVar4 != (undefined8 *)0x0) {
          *puVar4 = _DAT_0067d607;
          puVar4[1] = uVar3;
          *(undefined2 *)(puVar4 + 2) = 0x7265;
          puVar6 = (undefined8 *)0x12;
          if (lStack_90 == lStack_a0) goto LAB_01e795b0;
          goto LAB_01e79470;
        }
LAB_01e795c6:
        (*(code *)PTR_DAT_0415a1e8)(uVar7,puVar6);
        goto LAB_01e796c9;
      }
      uVar3 = (*(code *)PTR_strlen_0415b328)(lVar2);
      (*(code *)PTR_DAT_0415aa20)(acStack_60,lVar2,uVar3);
      puVar6 = puStack_50;
      uVar3 = uStack_58;
      if (acStack_60[0] != '\0') {
        uStack_48 = uStack_58;
        puStack_40 = puStack_50;
        (*(code *)PTR_DAT_0415a318)(&UNK_00458be1,0x2b,&uStack_48,&UNK_04003638,&UNK_04003e88);
        goto LAB_01e796c9;
      }
      if ((long)puStack_50 < 0) {
        uVar7 = 0;
        puVar6 = unaff_R15;
        goto LAB_01e795c6;
      }
      if (puStack_50 == (undefined8 *)0x0) {
        unaff_R15 = (undefined8 *)0x1;
        puVar6 = (undefined8 *)0x0;
        puVar4 = (undefined8 *)0x1;
        if (lStack_90 == lStack_a0) {
LAB_01e795b0:
          lVar2 = lStack_90;
          (*(code *)PTR_DAT_0415b188)(&lStack_a0);
          lStack_90 = lVar2;
        }
      }
      else {
        uVar7 = 1;
        puVar4 = (undefined8 *)(*(code *)PTR_DAT_0415a1f8)(puStack_50,1);
        if (puVar4 == (undefined8 *)0x0) goto LAB_01e795c6;
        (*(code *)PTR_memcpy_0415a260)(puVar4,uVar3,puVar6);
        unaff_R15 = puVar4;
        if (lStack_90 == lStack_a0) goto LAB_01e795b0;
      }
LAB_01e79470:
      puStack_98[lStack_90 * 3] = puVar6;
      puStack_98[lStack_90 * 3 + 1] = puVar4;
      puStack_98[lStack_90 * 3 + 2] = puVar6;
      lStack_90 = lStack_90 + 1;
      lVar8 = lVar8 + 4;
    } while (lStack_68 << 2 != lVar8);
  }
  if (lStack_78 != 0) {
    (*(code *)PTR_DAT_0415a198)(lStack_88);
  }
  puVar5 = (undefined4 *)(*(code *)PTR_DAT_0415a1f8)(4,1);
  lVar8 = lStack_90;
  if (puVar5 != (undefined4 *)0x0) {
    *puVar5 = 0x656e6f4e;
    if (lStack_90 == lStack_a0) {
      (*(code *)PTR_DAT_0415b188)(&lStack_a0);
    }
    puVar6 = puStack_98;
    if (lVar8 != 0) {
      (*(code *)PTR_memmove_0415a668)(puStack_98 + 3,puStack_98,lVar8 * 0x18);
    }
    *puVar6 = 4;
    puVar6[1] = puVar5;
    puVar6[2] = 4;
    plStack_80[2] = lVar8 + 1;
    *plStack_80 = lStack_a0;
    plStack_80[1] = (long)puStack_98;
    return;
  }
  (*(code *)PTR_DAT_0415a1e8)(1,4);
LAB_01e796c9:
                    /* WARNING: Does not return */
  pcVar1 = (code *)invalidInstructionException();
  (*pcVar1)();
}

