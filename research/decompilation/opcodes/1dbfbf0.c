
/* WARNING: Possible PIC construction at 0x01ebfd4d: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01ebfd52) */

void FUN_01ebfbf0(long param_1,uint param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  long lVar3;
  ulong uVar4;
  undefined8 uVar5;
  uint uVar6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined *puStack_38;
  char cStack_30;
  char cStack_2f;
  
  uVar4 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar4 & 0x20000000) == 0) {
    lVar3 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(long *)(param_1 + 0x4a940) = lVar3 + 0x1000002c;
    if ((uVar4 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(long *)(param_1 + 0x4a940) = lVar3 + 0x9000002c;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar4 | 2;
    uVar5 = 0xffffffffbfc00380;
    if ((uVar4 & 0x400000) == 0) {
      uVar5 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar5;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
    return;
  }
  uVar8 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar8 & 0xc0000000) == 0x80000000) {
LAB_01ebfd00:
    puStack_38 = (undefined *)(ulong)((uint)uVar8 & 0x1fffffff);
    cStack_30 = (uVar8 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar8 >> 0x20) == -0x70000000) {
      uVar8 = uVar8 | 0xa0000000;
      goto LAB_01ebfd00;
    }
    func_0x0205ff30(&puStack_38,param_1,uVar8,0);
    if (cStack_2f != '\0') {
      return;
    }
    uVar4 = *(ulong *)(param_1 + 0x4a938);
  }
  uVar5 = *(undefined8 *)
           (param_1 + 0x497c8 + (ulong)(0x1f - ((uVar4 & 0x4000000) == 0) & param_2 >> 0x10) * 8);
  if (cStack_30 != '\x01') {
    lVar3 = 7;
    if (((ulong)puStack_38 & 0xffffffffff000000) != 0x4000000) {
      lVar3 = 0;
    }
    lVar9 = 0xc;
    if (&UNK_03efffff < puStack_38) {
      lVar9 = lVar3;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar9;
    if (puStack_38 < (undefined *)0x20000000) {
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(param_1 + 0x38720 + ((ulong)puStack_38 >> 0x10) * 8))();
      return;
    }
    (*(code *)PTR_DAT_0415a238)((ulong)puStack_38 >> 0x10,0x2000,&UNK_040043b0);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar4 = (ulong)((uint)(uVar8 >> 4) & 0x1ff);
  lVar3 = param_1 + uVar4 * 0x18;
  puVar10 = (undefined4 *)(lVar3 + 0x8720);
  uVar11 = (uint)puStack_38;
  if (*(char *)(param_1 + 0x8736 + uVar4 * 0x18) != '\0') {
    uVar7 = *(uint *)(lVar3 + 0x8730);
    if ((uVar7 & 0x1ffffffc) == (uVar11 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar3 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar6 = (*(ushort *)(lVar3 + 0x8734) | uVar7) & 0x1ffffffc;
      uVar4 = (ulong)(uVar7 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar4))(param_1,uVar6,*puVar10,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar4))
                (param_1,uVar6 | 4,*(undefined4 *)(lVar3 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar4))
                (param_1,uVar6 | 8,*(undefined4 *)(lVar3 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar4))
                (param_1,uVar6 | 0xc,*(undefined4 *)(lVar3 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar3 + 0x8736) = 1;
  *(uint *)(lVar3 + 0x8730) = uVar11 & 0xfffff000;
  uVar7 = ((uint)*(ushort *)(lVar3 + 0x8734) | uVar11 & 0xfffff000) & 0x1ffffffc;
  uVar4 = (ulong)(uVar11 >> 0xd & 0xfff8);
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar4))(param_1,uVar7,0x10);
  *puVar10 = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar4))(param_1,uVar7 | 4,0x10);
  *(undefined4 *)(lVar3 + 0x8724) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar4))(param_1,uVar7 | 8,0x10);
  *(undefined4 *)(lVar3 + 0x8728) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar4))(param_1,uVar7 | 0xc,0x10);
  *(undefined4 *)(lVar3 + 0x872c) = uVar2;
code_r0x01e832b7:
  *(int *)((long)puVar10 + (ulong)(uVar11 & 0xc)) = (int)((ulong)uVar5 >> 0x20);
  *(undefined1 *)(lVar3 + 0x8737) = 1;
  return;
}

