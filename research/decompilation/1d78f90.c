
void FUN_01e78f90(long param_1,uint param_2,long param_3)

{
  long lVar1;
  long lVar2;
  code *pcVar3;
  undefined *puVar4;
  long lVar5;
  undefined8 uVar6;
  ulong uVar7;
  uint uStack_7c;
  uint *puStack_78;
  undefined *puStack_70;
  long lStack_68;
  long lStack_60;
  long lStack_58;
  ulong uStack_50;
  undefined *puStack_48;
  long lStack_40;
  
  uStack_7c = param_2;
  func_0x01e78c90(&lStack_60);
  if ((int)param_2 < 0) {
    uVar7 = param_3 - 1;
    if (3 < uVar7) {
      (*(code *)PTR_DAT_0415a238)(uVar7,4,&UNK_04003e58);
      goto LAB_01e791e1;
    }
    lVar5 = param_1 + uVar7 * 0x18;
    lVar1 = *(long *)(param_1 + 0x120 + uVar7 * 0x18);
    if ((lVar1 != -1) && (lVar1 != 0)) {
      (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(lVar5 + 0x128));
    }
    *(undefined8 *)(lVar5 + 0x120) = 0xffffffffffffffff;
    goto joined_r0x01e79077;
  }
  if ((int)uStack_50 <= (int)param_2) {
    (*(code *)PTR_DAT_0415deb8)(&UNK_0067d5d8,0x35);
    goto joined_r0x01e79077;
  }
  uVar7 = (ulong)param_2;
  if (uStack_50 <= uVar7) {
    (*(code *)PTR_DAT_0415a238)(uVar7,uStack_50,&UNK_04003e10);
    goto LAB_01e791e1;
  }
  lVar5 = (*(code *)PTR_DAT_0415f488)(*(undefined4 *)(lStack_58 + uVar7 * 4));
  if (lVar5 == 0) {
    puStack_78 = &uStack_7c;
    puStack_70 = PTR_DAT_0415b140;
    (*(code *)PTR_DAT_0415deb8)(&UNK_003bb10e,&puStack_78);
    goto joined_r0x01e79077;
  }
  uVar6 = (*(code *)PTR_strlen_0415b328)(lVar5);
  (*(code *)PTR_DAT_0415aa20)(&puStack_78,lVar5,uVar6);
  puVar4 = puStack_70;
  if ((char)puStack_78 != '\0') {
    puStack_48 = puStack_70;
    lStack_40 = lStack_68;
    (*(code *)PTR_DAT_0415a318)(&UNK_00458be1,0x2b,&puStack_48,&UNK_04003638,&UNK_04003e28);
    goto LAB_01e791e1;
  }
  if (lStack_68 < 0) {
    uVar6 = 0;
LAB_01e79020:
    (*(code *)PTR_DAT_0415a1e8)(uVar6,lStack_68);
  }
  else {
    if (lStack_68 == 0) {
      lVar5 = 1;
    }
    else {
      uVar6 = 1;
      lVar5 = (*(code *)PTR_DAT_0415a1f8)(lStack_68,1);
      if (lVar5 == 0) goto LAB_01e79020;
      (*(code *)PTR_memcpy_0415a260)(lVar5,puVar4,lStack_68);
    }
    if (param_3 - 1U < 4) {
      lVar1 = param_1 + (param_3 + -1) * 0x18;
      lVar2 = *(long *)(param_1 + 0x120 + (param_3 + -1) * 0x18);
      if ((lVar2 != -1) && (lVar2 != 0)) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(lVar1 + 0x128));
      }
      *(long *)(lVar1 + 0x120) = lStack_68;
      *(long *)(lVar1 + 0x128) = lVar5;
      *(long *)(lVar1 + 0x130) = lStack_68;
joined_r0x01e79077:
      if (lStack_60 != 0) {
        (*(code *)PTR_DAT_0415a198)(lStack_58);
      }
      return;
    }
    (*(code *)PTR_DAT_0415a238)(param_3 + -1,4,&UNK_04003e40);
  }
LAB_01e791e1:
                    /* WARNING: Does not return */
  pcVar3 = (code *)invalidInstructionException();
  (*pcVar3)();
}

