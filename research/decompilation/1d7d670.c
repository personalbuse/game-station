
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01e7d670(long param_1)

{
  char cVar1;
  code *pcVar2;
  undefined *puVar3;
  ulong uVar4;
  long lVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uStack_38;
  
  if ((*(long *)(param_1 + 0xd30) != -1) && (*(long *)(param_1 + 0xff8) != 0)) {
    return;
  }
  lVar5 = param_1 + 0x4afc0;
  if (*(char *)(param_1 + 0x4b400) == '\0') {
    if (*(char *)(param_1 + 0x4b350) == '\0') {
      if (*(char *)(param_1 + 0x4b370) == '\0') {
        if (*(char *)(param_1 + 0x4b390) != '\x01') goto LAB_01e7d8d2;
        lVar5 = *(long *)(param_1 + 0x4b380);
        uVar9 = *(ulong *)(param_1 + 0x4b388);
        *(undefined1 *)(param_1 + 0x4b390) = 0;
        uStack_38 = 0x100;
      }
      else {
        lVar5 = *(long *)(param_1 + 0x4b288);
        uStack_38 = 0x40;
        if (lVar5 != 0) {
          lVar7 = 0;
          do {
            if (*(char *)(*(long *)(param_1 + 0x4b280) + lVar7) == '\x04') {
              uStack_38 = 0x100;
              goto LAB_01e7d83d;
            }
            lVar7 = lVar7 + 1;
          } while (lVar5 != lVar7);
          lVar7 = 0;
          do {
            if (*(char *)(*(long *)(param_1 + 0x4b280) + lVar7) == '\x03') {
              uStack_38 = 0xc0;
              break;
            }
            lVar7 = lVar7 + 1;
          } while (lVar5 != lVar7);
        }
LAB_01e7d83d:
        lVar5 = *(long *)(param_1 + 0x4b360);
        uVar9 = *(ulong *)(param_1 + 0x4b368);
        *(undefined1 *)(param_1 + 0x4b370) = 0;
      }
    }
    else {
      uStack_38 = 4;
      if (*(long *)(param_1 + 0x4b288) != 0) {
        lVar5 = 0;
        do {
          if (*(char *)(*(long *)(param_1 + 0x4b280) + lVar5) == '\0') {
            uStack_38 = 1;
            break;
          }
          lVar5 = lVar5 + 1;
        } while (*(long *)(param_1 + 0x4b288) != lVar5);
      }
      lVar5 = *(long *)(param_1 + 0x4b340);
      uVar9 = *(ulong *)(param_1 + 0x4b348);
      *(undefined1 *)(param_1 + 0x4b350) = 0;
    }
    puVar3 = PTR_memcpy_0415a260;
    uVar8 = 0;
    uVar6 = 0;
    do {
      uVar4 = *(ulong *)(param_1 + 0x990);
      if (uVar4 <= uVar8) goto LAB_01e7d948;
      lVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x988) + uVar8 * 4) * 0x200;
      uVar4 = lVar7 + 0x200;
      if (*(ulong *)(param_1 + 0x4b3c8) < uVar4) {
        (*(code *)PTR_DAT_0415a1e0)(lVar7,uVar4,*(ulong *)(param_1 + 0x4b3c8),&UNK_04004128);
LAB_01e7d92b:
        uVar4 = (*(code *)PTR_DAT_0415a1e0)(uVar4,uVar4 + 0x200,uVar9,&UNK_04004110);
LAB_01e7d948:
        (*(code *)PTR_DAT_0415a238)(uVar8,uVar4,&UNK_040040f8);
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
      uVar4 = uVar6;
      if (uVar9 < uVar6 + 0x200) goto LAB_01e7d92b;
      uVar8 = uVar8 + 1;
      (*(code *)puVar3)(lVar7 + *(long *)(param_1 + 0x4b3c0),uVar6 + lVar5,0x200);
      uVar6 = uVar6 + 0x200;
    } while (uStack_38 != uVar8);
    *(undefined1 *)(param_1 + 0x4b3d0) = 1;
    goto LAB_01e7d8d2;
  }
  if (*(char *)(param_1 + 0x4b350) == '\0') {
    if (*(char *)(param_1 + 0x4b370) != '\0') goto LAB_01e7d741;
LAB_01e7d6bc:
    if (*(char *)(param_1 + 0x4b390) != '\0') goto LAB_01e7d75b;
LAB_01e7d6c9:
    cVar1 = *(char *)(param_1 + 0x4b3f8);
  }
  else {
    FUN_01e7d040(lVar5,1);
    if (*(char *)(param_1 + 0x4b370) == '\0') goto LAB_01e7d6bc;
LAB_01e7d741:
    FUN_01e7d040(lVar5,2);
    if (*(char *)(param_1 + 0x4b390) == '\0') goto LAB_01e7d6c9;
LAB_01e7d75b:
    FUN_01e7d040(lVar5,5);
    cVar1 = *(char *)(param_1 + 0x4b3f8);
  }
  if (cVar1 != '\0') {
    FUN_01e7d040(lVar5,8);
  }
LAB_01e7d8d2:
  if (*(char *)(param_1 + 0x4b3b0) != '\0') {
    FUN_01e7d040(param_1 + 0x4afc0,6);
  }
  if (*(char *)(param_1 + 0x4b3d0) == '\0') {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x01e7d068. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_00456e98 + _UNK_00456eb0))(param_1 + 0x4afc0);
  return;
}

