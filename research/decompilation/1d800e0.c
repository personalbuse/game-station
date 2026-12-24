
/* WARNING: Possible PIC construction at 0x01e8021f: Changing call to branch */
/* WARNING: Possible PIC construction at 0x01e80545: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01e80224) */
/* WARNING: Removing unreachable block (ram,0x01e8054a) */

void FUN_01e800e0(long param_1,uint param_2,uint param_3,uint param_4)

{
  code *pcVar1;
  uint uVar2;
  long lVar3;
  ulong uVar4;
  undefined8 uVar5;
  long unaff_RBX;
  ulong unaff_RBP;
  uint uVar6;
  ulong uVar7;
  undefined8 unaff_R14;
  undefined *puStack_30;
  undefined4 uStack_28;
  undefined8 uStack_24;
  undefined1 uStack_1c;
  undefined2 uStack_1b;
  undefined1 uStack_19;
  
  uVar6 = param_2 >> 2 & 0x3fff;
  uVar7 = (ulong)uVar6;
  switch(uVar7) {
  case 2:
    uVar6 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x3028);
    *(uint *)(param_1 + 0x3028) = uVar6;
    if (*(int *)(param_1 + 0x3034) == 0) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      if (*(int *)(param_1 + 0x3038) == 0) {
        *(undefined1 *)(param_1 + 0x304c) = 1;
code_r0x01e80246:
        *(uint *)(param_1 + 0x3040) = uVar6;
        *(undefined8 *)(param_1 + 0x3044) = *(undefined8 *)(param_1 + 0x3020);
        *(undefined4 *)(param_1 + 0x3038) = 1;
        *(byte *)(param_1 + 0x3030) = *(byte *)(param_1 + 0x3030) | 4;
        uStack_28 = *(undefined4 *)(param_1 + 0x3040);
        uStack_24 = *(undefined8 *)(param_1 + 0x3044);
        uStack_1c = *(undefined1 *)(param_1 + 0x304c);
        uStack_1b = *(undefined2 *)(param_1 + 0x304d);
        uStack_19 = *(undefined1 *)(param_1 + 0x304f);
        puStack_30 = (undefined *)0x1e802aa;
        func_0x01e80790(param_1,&uStack_28);
        return;
      }
      *(undefined1 *)(param_1 + 0x305c) = 1;
code_r0x01e801a6:
      *(uint *)(param_1 + 0x3050) = uVar6;
      *(undefined8 *)(param_1 + 0x3054) = *(undefined8 *)(param_1 + 0x3020);
      *(undefined4 *)(param_1 + 0x3034) = 1;
      *(byte *)(param_1 + 0x3030) = *(byte *)(param_1 + 0x3030) | 8;
      return;
    }
    break;
  case 3:
    uVar6 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x302c);
    *(uint *)(param_1 + 0x302c) = uVar6;
    if (*(int *)(param_1 + 0x3034) == 0) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      if (*(int *)(param_1 + 0x3038) == 0) {
        *(undefined1 *)(param_1 + 0x304c) = 2;
        goto code_r0x01e80246;
      }
      *(undefined1 *)(param_1 + 0x305c) = 2;
      goto code_r0x01e801a6;
    }
    break;
  case 4:
    if (*(char *)(param_1 + 0x86f8) != '\0') {
      *(uint *)(param_1 + 0x8708) = param_3;
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      return;
    }
    uVar6 = *(uint *)(param_1 + 0x8708);
    *(undefined4 *)(param_1 + 0x8708) = 0;
    if (uVar6 != 0) {
      unaff_RBP = (ulong)param_3;
      register0x00000020 = (BADSPACEBASE *)&puStack_30;
      puStack_30 = (undefined *)0x1e80224;
      unaff_RBX = param_1;
      param_3 = uVar6;
    }
    *(ulong *)((long)register0x00000020 + -8) = unaff_RBP;
    *(undefined8 *)((long)register0x00000020 + -0x10) = unaff_R14;
    *(long *)((long)register0x00000020 + -0x18) = unaff_RBX;
    uVar6 = *(uint *)(param_1 + 0x3030);
    if ((param_3 & 3) == 2) {
      *(undefined1 *)(param_1 + 0x49a40) = 0;
      *(undefined **)((long)register0x00000020 + -0x20) = &UNK_01e80414;
      func_0x01ec0150(param_1);
      uVar2 = *(uint *)(param_1 + 0x3030) | 1;
      *(uint *)(param_1 + 0x3030) = uVar2;
      *(undefined1 *)(param_1 + 0x8714) = 0;
    }
    else {
      uVar2 = uVar6;
      if ((param_3 & 3) == 1) {
        uVar2 = uVar6 & 0xfffffffe;
        *(uint *)(param_1 + 0x3030) = uVar2;
      }
    }
    if ((param_3 & 4) != 0) {
      *(uint *)(param_1 + 0x3030) = uVar2 & 0xfffffffd;
    }
    if ((param_3 & 0x18) == 0x10) {
      uVar2 = *(uint *)(param_1 + 0x4af38) | 1;
      *(uint *)(param_1 + 0x4af38) = uVar2;
      uVar7 = *(ulong *)(param_1 + 0x4a938);
      if (((uint)uVar7 & 7) == 1) {
        uVar4 = *(ulong *)(param_1 + 0x4a940);
        if ((*(uint *)(param_1 + 0x4af3c) & uVar2) != 0) {
          uVar4 = uVar4 | 0x400;
          *(ulong *)(param_1 + 0x4a940) = uVar4;
        }
        if (((uint)uVar7 & (uint)uVar4 & 0xff00) != 0) {
          if (*(char *)(param_1 + 0x4af20) == '\0') {
            *(undefined8 *)(param_1 + 0x49a48) = *(undefined8 *)(param_1 + 0x4a920);
            *(undefined1 *)(param_1 + 0x49a50) = 1;
            *(undefined **)((long)register0x00000020 + -0x20) = &UNK_01e8054a;
            goto code_r0x01ec0150;
          }
          uVar4 = (ulong)((uint)uVar4 & 0xff00);
          *(ulong *)(param_1 + 0x4a940) = uVar4;
          *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
          if ((*(byte *)(param_1 + 0x48d88) < 9) &&
             ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
            *(ulong *)(param_1 + 0x4a940) = uVar4 | 0x80000000;
            *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
          }
          *(ulong *)(param_1 + 0x4a938) = uVar7 + 2;
          uVar5 = 0xffffffffbfc00380;
          if ((uVar7 & 0x400000) == 0) {
            uVar5 = 0xffffffff80000180;
          }
          *(undefined8 *)(param_1 + 0x48d90) = uVar5;
          *(undefined1 *)(param_1 + 0x48d88) = 6;
          *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
        }
      }
code_r0x01e80513:
      if ((param_3 & 0x60) == 0x20) goto code_r0x01e80554;
code_r0x01e8051d:
      if ((param_3 & 0x60) == 0x40) {
        uVar2 = *(uint *)(param_1 + 0x3030) | 0x20;
        goto code_r0x01e8055d;
      }
    }
    else {
      if (((param_3 & 0x18) != 8) ||
         (uVar2 = *(uint *)(param_1 + 0x4af38) & 0xfffffffe, *(uint *)(param_1 + 0x4af38) = uVar2,
         (*(uint *)(param_1 + 0x4af3c) & uVar2) != 0)) goto code_r0x01e80513;
      *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
      if ((param_3 & 0x60) != 0x20) goto code_r0x01e8051d;
code_r0x01e80554:
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffffdf;
code_r0x01e8055d:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    if ((param_3 & 0x180) == 0x80) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffffbf;
code_r0x01e8058c:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x180) == 0x100) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x40;
      goto code_r0x01e8058c;
    }
    if ((param_3 & 0x600) == 0x200) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffff7f;
code_r0x01e805bf:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x600) == 0x400) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x80;
      goto code_r0x01e805bf;
    }
    if ((param_3 & 0x1800) == 0x800) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffeff;
code_r0x01e805f2:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x1800) == 0x1000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x100;
      goto code_r0x01e805f2;
    }
    if ((param_3 & 0x6000) == 0x2000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffdff;
code_r0x01e80625:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x6000) == 0x4000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x200;
      goto code_r0x01e80625;
    }
    if ((param_3 & 0x18000) == 0x8000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffbff;
code_r0x01e80658:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x18000) == 0x10000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x400;
      goto code_r0x01e80658;
    }
    if ((param_3 & 0x60000) == 0x20000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffff7ff;
code_r0x01e8068b:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x60000) == 0x40000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x800;
      goto code_r0x01e8068b;
    }
    if ((param_3 & 0x180000) == 0x80000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffefff;
code_r0x01e806be:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x180000) == 0x100000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x1000;
      goto code_r0x01e806be;
    }
    uVar2 = *(uint *)(param_1 + 0x3030);
    if ((param_3 & 0x600000) == 0x200000) {
      uVar2 = uVar2 & 0xffffdfff;
code_r0x01e806ee:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x600000) == 0x400000) {
      uVar2 = uVar2 | 0x2000;
      goto code_r0x01e806ee;
    }
    if ((param_3 & 0x1800000) == 0x800000) {
      uVar2 = uVar2 & 0xffffbfff;
code_r0x01e80716:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((param_3 & 0x1800000) == 0x1000000) {
      uVar2 = uVar2 | 0x4000;
      goto code_r0x01e80716;
    }
    if (((uVar6 & 1) != 0) && ((uVar2 & 1) == 0)) {
      *(undefined1 *)(param_1 + 0x86f7) = 0;
      *(byte *)(param_1 + 0x86f9) = (byte)uVar2 >> 5 & 1;
      *(undefined4 *)(param_1 + 0x870c) = 0;
      *(undefined4 *)(param_1 + 0x4b5c0) = 0;
      if (*(int *)(param_1 + 0x3038) != 1) {
        *(undefined **)((long)register0x00000020 + -0x20) = &UNK_01e80769;
        lVar3 = func_0x02061eb0(param_1);
        *(long *)(param_1 + 0x49a38) = lVar3 + *(long *)(param_1 + 0x4a920);
        *(undefined1 *)(param_1 + 0x49a40) = 1;
code_r0x01ec0150:
        *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
        uVar7 = 0xffffffffffffffff;
        if ((*(char *)(param_1 + 0x499e0) != '\0') &&
           (uVar4 = *(ulong *)(param_1 + 0x499d8), uVar4 != 0xffffffffffffffff)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 0;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x499e8), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 1;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x499f8), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 2;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a08), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 3;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a18), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 4;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a28), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 5;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a38), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 6;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a48), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 7;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a58), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 8;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a68), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 9;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a78), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 10;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a88), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49a98), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49aa8), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
           (uVar4 = *(ulong *)(param_1 + 0x49ab8), uVar4 < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = uVar4;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
          uVar7 = uVar4;
        }
        if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar7)) {
          *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
          *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
        }
        return;
      }
      *(undefined1 *)(param_1 + 0x8714) = 1;
    }
    return;
  default:
    if (uVar6 < 8) {
      *(uint *)(param_1 + 0x3020 + uVar7 * 4) =
           param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x3020 + uVar7 * 4);
      return;
    }
    goto LAB_01e802ca;
  case 7:
    *(uint *)(param_1 + 0x303c) = *(uint *)(param_1 + 0x303c) & ~param_4;
    return;
  }
  uVar7 = 0x29;
  puStack_30 = (undefined *)0x1e802ca;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_0067d67f,0x29,&UNK_040041e8);
LAB_01e802ca:
  puStack_30 = &UNK_01e802df;
  (*(code *)PTR_DAT_0415a238)(uVar7,8,&UNK_04004158);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

