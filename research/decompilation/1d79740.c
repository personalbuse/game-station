
void FUN_01e79740(long *param_1)

{
  code *pcVar1;
  undefined8 *puVar2;
  long lVar3;
  undefined8 uVar4;
  long *plVar5;
  long *plVar6;
  long lVar7;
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
  long *plStack_50;
  undefined8 uStack_48;
  long *plStack_40;
  
  lStack_a0 = 0;
  puStack_98 = (undefined8 *)0x8;
  lStack_90 = 0;
  func_0x01e78c90(&lStack_78);
  lStack_88 = lStack_70;
  plStack_80 = param_1;
  if (lStack_68 == 0) {
    lVar3 = 0;
  }
  else {
    lVar7 = 0;
    do {
      lVar3 = (*(code *)PTR_DAT_0415f488)(*(undefined4 *)(lStack_88 + lVar7));
      if (lVar3 == 0) {
        plVar6 = (long *)0x1;
        plVar5 = (long *)0x0;
        if (lStack_90 == lStack_a0) goto LAB_01e798a0;
        goto LAB_01e797a0;
      }
      uVar4 = (*(code *)PTR_strlen_0415b328)(lVar3);
      (*(code *)PTR_DAT_0415aa20)(acStack_60,lVar3,uVar4);
      plVar5 = plStack_50;
      uVar4 = uStack_58;
      if (acStack_60[0] != '\0') {
        uStack_48 = uStack_58;
        plStack_40 = plStack_50;
        (*(code *)PTR_DAT_0415a318)(&UNK_00458be1,0x2b,&uStack_48,&UNK_04003638,&UNK_04003ea0);
        goto LAB_01e79985;
      }
      if ((long)plStack_50 < 0) {
        uVar4 = 0;
LAB_01e798b2:
        (*(code *)PTR_DAT_0415a1e8)(uVar4,param_1);
LAB_01e79985:
                    /* WARNING: Does not return */
        pcVar1 = (code *)invalidInstructionException();
        (*pcVar1)();
      }
      if (plStack_50 == (long *)0x0) {
        param_1 = (long *)0x1;
        plVar5 = (long *)0x0;
        plVar6 = (long *)0x1;
        if (lStack_90 == lStack_a0) {
LAB_01e798a0:
          lVar3 = lStack_90;
          (*(code *)PTR_DAT_0415b188)(&lStack_a0);
          lStack_90 = lVar3;
        }
      }
      else {
        param_1 = (long *)(*(code *)PTR_DAT_0415a1f8)(plStack_50,1);
        if (param_1 == (long *)0x0) {
          uVar4 = 1;
          param_1 = plVar5;
          goto LAB_01e798b2;
        }
        (*(code *)PTR_memcpy_0415a260)(param_1,uVar4,plVar5);
        plVar6 = param_1;
        if (lStack_90 == lStack_a0) goto LAB_01e798a0;
      }
LAB_01e797a0:
      puStack_98[lStack_90 * 3] = plVar5;
      puStack_98[lStack_90 * 3 + 1] = plVar6;
      puStack_98[lStack_90 * 3 + 2] = plVar5;
      lVar3 = lStack_90 + 1;
      lVar7 = lVar7 + 4;
      lStack_90 = lVar3;
    } while (lStack_68 << 2 != lVar7);
  }
  if (lStack_78 != 0) {
    (*(code *)PTR_DAT_0415a198)(lStack_88);
    lVar3 = lStack_90;
  }
  if (lVar3 == lStack_a0) {
    (*(code *)PTR_DAT_0415b188)(&lStack_a0);
  }
  puVar2 = puStack_98;
  if (lVar3 != 0) {
    (*(code *)PTR_memmove_0415a668)(puStack_98 + 3,puStack_98,lVar3 * 0x18);
  }
  *puVar2 = 0;
  puVar2[1] = 1;
  puVar2[2] = 0;
  plStack_80[2] = lVar3 + 1;
  *plStack_80 = lStack_a0;
  plStack_80[1] = (long)puStack_98;
  return;
}

