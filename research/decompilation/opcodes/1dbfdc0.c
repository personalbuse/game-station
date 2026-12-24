
void FUN_01ebfdc0(long param_1,uint param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  long lVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  undefined4 *puVar12;
  uint uVar13;
  undefined *in_stack_ffffffffffffffd8;
  ulong in_stack_ffffffffffffffe0;
  
  uVar8 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar8 & 0x20000000) == 0) {
    lVar3 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(long *)(param_1 + 0x4a940) = lVar3 + 0x1000002c;
    if ((uVar8 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(long *)(param_1 + 0x4a940) = lVar3 + 0x9000002c;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar8 | 2;
    uVar4 = 0xffffffffbfc00380;
    if ((uVar8 & 0x400000) == 0) {
      uVar4 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar4;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
    return;
  }
  uVar11 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar11 & 0xc0000000) == 0x80000000) {
LAB_01ebfec6:
    in_stack_ffffffffffffffd8 = (undefined *)(ulong)((uint)uVar11 & 0x1fffffff);
    uVar10 = (ulong)((uVar11 & 0x20000000) == 0);
    if ((uVar8 & 0x4000000) == 0) goto LAB_01ebfee7;
LAB_01ebff47:
    uVar5 = (undefined4)*(undefined8 *)(param_1 + 0x497c8 + (ulong)(param_2 >> 0x10 & 0x1f) * 8);
  }
  else {
    if ((int)(uVar11 >> 0x20) == -0x70000000) {
      uVar11 = uVar11 | 0xa0000000;
      goto LAB_01ebfec6;
    }
    func_0x0205ff30(&stack0xffffffffffffffd8,param_1,uVar11,0);
    if ((char)(in_stack_ffffffffffffffe0 >> 8) != '\0') {
      return;
    }
    uVar10 = in_stack_ffffffffffffffe0 & 0xff;
    if ((*(ulong *)(param_1 + 0x4a938) & 0x4000000) != 0) goto LAB_01ebff47;
LAB_01ebfee7:
    uVar5 = (undefined4)
            (*(ulong *)(param_1 + 0x497c8 + (ulong)(param_2 >> 0x10 & 0x1e) * 8) >>
            ((ulong)((param_2 >> 0x10) << 5) & 0x3f));
  }
  if (uVar10 != 1) {
    lVar3 = 7;
    if (((ulong)in_stack_ffffffffffffffd8 & 0xffffffffff000000) != 0x4000000) {
      lVar3 = 0;
    }
    lVar9 = 0xc;
    if (&UNK_03efffff < in_stack_ffffffffffffffd8) {
      lVar9 = lVar3;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar9;
    if (in_stack_ffffffffffffffd8 < (undefined *)0x20000000) {
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(param_1 + 0x38720 + ((ulong)in_stack_ffffffffffffffd8 >> 0x10) * 8))();
      return;
    }
    (*(code *)PTR_DAT_0415a238)((ulong)in_stack_ffffffffffffffd8 >> 0x10,0x2000,&UNK_040043b0);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar8 = (ulong)((uint)(uVar11 >> 4) & 0x1ff);
  lVar3 = param_1 + uVar8 * 0x18;
  puVar12 = (undefined4 *)(lVar3 + 0x8720);
  uVar13 = (uint)in_stack_ffffffffffffffd8;
  if (*(char *)(param_1 + 0x8736 + uVar8 * 0x18) != '\0') {
    uVar7 = *(uint *)(lVar3 + 0x8730);
    if ((uVar7 & 0x1ffffffc) == (uVar13 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar3 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar6 = (*(ushort *)(lVar3 + 0x8734) | uVar7) & 0x1ffffffc;
      uVar8 = (ulong)(uVar7 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar8))(param_1,uVar6,*puVar12,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar6 | 4,*(undefined4 *)(lVar3 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar6 | 8,*(undefined4 *)(lVar3 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar6 | 0xc,*(undefined4 *)(lVar3 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar3 + 0x8736) = 1;
  *(uint *)(lVar3 + 0x8730) = uVar13 & 0xfffff000;
  uVar7 = ((uint)*(ushort *)(lVar3 + 0x8734) | uVar13 & 0xfffff000) & 0x1ffffffc;
  uVar8 = (ulong)(uVar13 >> 0xd & 0xfff8);
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar7,0x10);
  *puVar12 = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar7 | 4,0x10);
  *(undefined4 *)(lVar3 + 0x8724) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar7 | 8,0x10);
  *(undefined4 *)(lVar3 + 0x8728) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar7 | 0xc,0x10);
  *(undefined4 *)(lVar3 + 0x872c) = uVar2;
code_r0x01e832b7:
  *(undefined4 *)((long)puVar12 + (ulong)(uVar13 & 0xc)) = uVar5;
  *(undefined1 *)(lVar3 + 0x8737) = 1;
  return;
}

