
void FUN_0212b7e0(long param_1)

{
  char cVar1;
  long lVar2;
  long lVar3;
  code *pcVar4;
  ulong uVar5;
  undefined8 uVar6;
  long unaff_RBX;
  undefined1 uVar7;
  ulong uVar8;
  long *plVar9;
  long lVar10;
  ulong uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  long lStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  ulong *puStack_50;
  undefined *puStack_48;
  undefined8 *puStack_40;
  undefined *puStack_38;
  
  lVar2 = *(long *)(param_1 + 0xd30);
  plVar9 = (long *)(param_1 + 0xba0);
  lVar10 = 0;
  uVar8 = 0;
  do {
    cVar1 = *(char *)(param_1 + 0x19 + lVar10);
    if (cVar1 != '\0') {
      if (lVar2 == -1) {
        uVar5 = uVar8;
        if (3 < uVar8) {
          (*(code *)PTR_DAT_0415a238)(uVar8,4,&UNK_04003de0);
          goto LAB_0212b9b8;
        }
LAB_0212b87d:
        lVar3 = *(long *)(param_1 + 0x4b4c0 + uVar5 * 0x28);
        if (lVar3 == 0) {
          lVar3 = *(long *)(param_1 + 0x4b4c8 + uVar5 * 0x28);
          if (lVar3 != 0) {
            (*(code *)PTR_DAT_0415f468)(lVar3,0,0,0);
          }
        }
        else {
          (*(code *)PTR_DAT_0415f460)(lVar3,0,0,0);
        }
      }
      else if (uVar8 == *(ulong *)(param_1 + 0xff8)) {
        uVar5 = 0;
        goto LAB_0212b87d;
      }
      if (cVar1 == '\x01') {
        uVar7 = 2;
        uStack_70 = 9;
        puStack_78 = &UNK_00c8c65f;
      }
      else {
        if (cVar1 == '\x02') {
          if (3 < uVar8) {
LAB_0212b9b8:
            uVar6 = (*(code *)PTR_DAT_0415a238)(uVar8,4,&UNK_0401e3f0);
            if (unaff_RBX != 0) {
              (*(code *)PTR_DAT_0415a198)(uVar8);
            }
            func_0x03fdfb90(uVar6);
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          if (*plVar9 != 0) {
            uVar7 = 3;
            uStack_70 = 0xb;
            puStack_78 = &UNK_00c8c668;
            goto LAB_0212b90f;
          }
        }
        uVar7 = 1;
        uStack_70 = 6;
        puStack_78 = &UNK_00c8c659;
      }
LAB_0212b90f:
      puStack_50 = &uStack_80;
      puStack_48 = PTR_DAT_0415a7c0;
      puStack_40 = &puStack_78;
      puStack_38 = &UNK_02154870;
      uStack_80 = uVar8 + 1;
      (*(code *)PTR_DAT_0415a4f8)(&lStack_68,&UNK_003a8961,&puStack_50);
      uVar6 = uStack_60;
      unaff_RBX = lStack_68;
      func_0x0219d150(uStack_60,uStack_58,3000);
      if (unaff_RBX != 0) {
        (*(code *)PTR_DAT_0415a198)(uVar6);
      }
      *(undefined1 *)(param_1 + 0x18 + lVar10) = uVar7;
      *(undefined1 *)(param_1 + 0x19 + lVar10) = 0;
    }
    lVar10 = lVar10 + 0x20;
    plVar9 = plVar9 + 0xc;
    uVar8 = uVar8 + 1;
    if (lVar10 == 0xa0) {
      return;
    }
  } while( true );
}

