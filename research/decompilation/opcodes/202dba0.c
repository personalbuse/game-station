
/* WARNING: Possible PIC construction at 0x01e8021f: Changing call to branch */
/* WARNING: Possible PIC construction at 0x01e80545: Changing call to branch */
/* WARNING: Possible PIC construction at 0x01e81f8f: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01e8054a) */
/* WARNING: Removing unreachable block (ram,0x01e80224) */
/* WARNING: Removing unreachable block (ram,0x01e81f94) */
/* WARNING: Type propagation algorithm not settling */

void FUN_0212dba0(long param_1,uint param_2)

{
  code *pcVar1;
  uint uVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  ulong uVar6;
  undefined8 uVar7;
  long lVar8;
  long unaff_RBX;
  ulong unaff_RBP;
  uint uVar9;
  undefined8 unaff_R14;
  undefined *puStack_30;
  uint uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  undefined2 uStack_1b;
  undefined1 uStack_19;
  
  uVar5 = param_2 >> 0xb & 0x1f;
  uVar4 = (ulong)(param_2 >> 0x10 & 0x1f);
  if (7 < uVar5) {
    uStack_28 = uVar5 * 4 - 0x20;
    uVar5 = *(uint *)(param_1 + 0x4560 + uVar4 * 4);
    uStack_20 = (undefined4)unaff_RBX;
    uStack_1c = (undefined1)((ulong)unaff_RBX >> 0x20);
    uStack_1b = (undefined2)((ulong)unaff_RBX >> 0x28);
    uStack_19 = (undefined1)((ulong)unaff_RBX >> 0x38);
    uStack_24 = 0;
    uVar9 = uStack_28 >> 2 & 0x3fff;
    uVar4 = (ulong)uVar9;
    switch(uVar4) {
    case 0:
      if ((*(uint *)(param_1 + 0x4b59c) & 0x400) == 0) {
        *(uint *)(param_1 + 0x4b590) = uVar5 & 0xfffff8;
      }
      *(uint *)(param_1 + 0x4b59c) = *(uint *)(param_1 + 0x4b59c) | 0x400;
      break;
    case 1:
      *(uint *)(param_1 + 0x4b594) = uVar5 & 0xfffff8;
      uVar5 = *(uint *)(param_1 + 0x4b59c);
      if ((uVar5 & 0x400) != 0) {
        *(undefined4 *)(param_1 + 0x4b598) = *(undefined4 *)(param_1 + 0x4b590);
        uVar5 = uVar5 & 0xfffffbff;
        *(uint *)(param_1 + 0x4b59c) = uVar5;
      }
      if ((uVar5 & 2) != 0) {
        *(undefined1 *)(param_1 + 0x4b5c4) = 1;
        return;
      }
      uVar4 = 0;
      if (*(char *)(param_1 + 0x86f8) != '\0') {
        uVar4 = (ulong)(*(long *)(param_1 + 0x46e0) * 3) >> 1;
      }
      lVar8 = uVar4 + *(long *)(param_1 + 0x4a920);
      puStack_30 = &UNK_01e81e70;
      lVar3 = (*(code *)PTR_DAT_0415f528)(lVar8);
      *(uint *)(param_1 + 0x4b59c) = uVar5 | 0x28;
      *(undefined4 *)(param_1 + 0x4b5a8) = 0xffffff;
      if (lVar3 == 0) {
        return;
      }
      *(uint *)(param_1 + 0x4b59c) = uVar5 | 0x68;
      *(long *)(param_1 + 0x49a28) = lVar8 + lVar3;
      *(undefined1 *)(param_1 + 0x49a30) = 1;
      goto code_r0x01ec0150;
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
      break;
    case 3:
      if ((uVar5 & 1) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xfe;
      }
      if ((uVar5 & 2) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 1;
      }
      if ((uVar5 & 4) != 0) {
        uVar9 = *(uint *)(param_1 + 0x4b59c) & 0xfffffffd;
        *(uint *)(param_1 + 0x4b59c) = uVar9;
        if (*(char *)(param_1 + 0x4b5c4) != '\0') {
          uVar4 = 0;
          if (*(char *)(param_1 + 0x86f8) != '\0') {
            uVar4 = (ulong)(*(long *)(param_1 + 0x46e0) * 3) >> 1;
          }
          lVar8 = uVar4 + *(long *)(param_1 + 0x4a920);
          puStack_30 = &UNK_01e81f50;
          lVar3 = (*(code *)PTR_DAT_0415f528)(lVar8);
          *(uint *)(param_1 + 0x4b59c) = uVar9 | 0x28;
          *(undefined4 *)(param_1 + 0x4b5a8) = 0xffffff;
          if (lVar3 != 0) {
            *(uint *)(param_1 + 0x4b59c) = uVar9 | 0x68;
            *(long *)(param_1 + 0x49a28) = lVar8 + lVar3;
            *(undefined1 *)(param_1 + 0x49a30) = 1;
            goto code_r0x01ec0150;
          }
          *(undefined1 *)(param_1 + 0x4b5c4) = 0;
        }
      }
      if ((uVar5 & 8) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 2;
      }
      if ((uVar5 & 0x10) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xfb;
      }
      if ((uVar5 & 0x20) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 4;
      }
      if ((uVar5 & 0x40) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xef;
        *(undefined4 *)(param_1 + 0x4b5ac) = 0;
      }
      if ((char)uVar5 < '\0') {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xdf;
        *(undefined4 *)(param_1 + 0x4b5a8) = 0;
      }
      if ((uVar5 & 0x100) != 0) {
        *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xbf;
        *(undefined4 *)(param_1 + 0x4b5a4) = 0;
      }
      if ((uVar5 & 0x200) != 0) {
        *(undefined4 *)(param_1 + 0x4b5a0) = 0;
      }
      break;
    default:
      if (7 < uVar9) {
        puStack_30 = &UNK_01e8206d;
        (*(code *)PTR_DAT_0415a238)(uVar4,8,&UNK_040042d8);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      *(uint *)(param_1 + 0x4b590 + uVar4 * 4) = uVar5;
    }
    return;
  }
  uVar9 = *(uint *)(param_1 + 0x4560 + uVar4 * 4);
  uVar4 = (ulong)uVar9;
  uVar6 = (ulong)uVar5;
  switch(uVar6) {
  case 2:
    *(uint *)(param_1 + 0x3028) = uVar9;
    if (*(int *)(param_1 + 0x3034) == 0) {
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      if (*(int *)(param_1 + 0x3038) == 0) {
        *(undefined1 *)(param_1 + 0x304c) = 1;
code_r0x01e80246:
        *(uint *)(param_1 + 0x3040) = uVar9;
        *(undefined8 *)(param_1 + 0x3044) = *(undefined8 *)(param_1 + 0x3020);
        *(undefined4 *)(param_1 + 0x3038) = 1;
        *(byte *)(param_1 + 0x3030) = *(byte *)(param_1 + 0x3030) | 4;
        uStack_28 = *(uint *)(param_1 + 0x3040);
        uStack_24 = (undefined4)*(undefined8 *)(param_1 + 0x3044);
        uStack_20 = (undefined4)((ulong)*(undefined8 *)(param_1 + 0x3044) >> 0x20);
        uStack_1c = *(undefined1 *)(param_1 + 0x304c);
        uStack_1b = *(undefined2 *)(param_1 + 0x304d);
        uStack_19 = *(undefined1 *)(param_1 + 0x304f);
        puStack_30 = &UNK_01e802aa;
        func_0x01e80790(param_1,&uStack_28);
        return;
      }
      *(undefined1 *)(param_1 + 0x305c) = 1;
code_r0x01e801a6:
      *(uint *)(param_1 + 0x3050) = uVar9;
      *(undefined8 *)(param_1 + 0x3054) = *(undefined8 *)(param_1 + 0x3020);
      *(undefined4 *)(param_1 + 0x3034) = 1;
      *(byte *)(param_1 + 0x3030) = *(byte *)(param_1 + 0x3030) | 8;
      return;
    }
    break;
  case 3:
    *(uint *)(param_1 + 0x302c) = uVar9;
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
      *(uint *)(param_1 + 0x8708) = uVar9;
      *(undefined1 *)(param_1 + 0x86f9) = 1;
      return;
    }
    uVar5 = *(uint *)(param_1 + 0x8708);
    *(undefined4 *)(param_1 + 0x8708) = 0;
    if (uVar5 != 0) {
      register0x00000020 = (BADSPACEBASE *)&puStack_30;
      puStack_30 = &UNK_01e80224;
      unaff_RBX = param_1;
      unaff_RBP = uVar4;
      uVar4 = (ulong)uVar5;
    }
    *(ulong *)((long)register0x00000020 + -8) = unaff_RBP;
    *(undefined8 *)((long)register0x00000020 + -0x10) = unaff_R14;
    *(long *)((long)register0x00000020 + -0x18) = unaff_RBX;
    uVar5 = *(uint *)(param_1 + 0x3030);
    uVar9 = (uint)uVar4;
    if ((uVar9 & 3) == 2) {
      *(undefined1 *)(param_1 + 0x49a40) = 0;
      *(undefined **)((long)register0x00000020 + -0x20) = &UNK_01e80414;
      func_0x01ec0150(param_1);
      uVar2 = *(uint *)(param_1 + 0x3030) | 1;
      *(uint *)(param_1 + 0x3030) = uVar2;
      *(undefined1 *)(param_1 + 0x8714) = 0;
    }
    else {
      uVar2 = uVar5;
      if ((uVar9 & 3) == 1) {
        uVar2 = uVar5 & 0xfffffffe;
        *(uint *)(param_1 + 0x3030) = uVar2;
      }
    }
    if ((uVar4 & 4) != 0) {
      *(uint *)(param_1 + 0x3030) = uVar2 & 0xfffffffd;
    }
    if ((uVar9 & 0x18) == 0x10) {
      uVar2 = *(uint *)(param_1 + 0x4af38) | 1;
      *(uint *)(param_1 + 0x4af38) = uVar2;
      uVar4 = *(ulong *)(param_1 + 0x4a938);
      if (((uint)uVar4 & 7) == 1) {
        uVar6 = *(ulong *)(param_1 + 0x4a940);
        if ((*(uint *)(param_1 + 0x4af3c) & uVar2) != 0) {
          uVar6 = uVar6 | 0x400;
          *(ulong *)(param_1 + 0x4a940) = uVar6;
        }
        if (((uint)uVar4 & (uint)uVar6 & 0xff00) != 0) {
          if (*(char *)(param_1 + 0x4af20) == '\0') {
            *(undefined8 *)(param_1 + 0x49a48) = *(undefined8 *)(param_1 + 0x4a920);
            *(undefined1 *)(param_1 + 0x49a50) = 1;
            *(undefined **)((long)register0x00000020 + -0x20) = &UNK_01e8054a;
            goto code_r0x01ec0150;
          }
          uVar6 = (ulong)((uint)uVar6 & 0xff00);
          *(ulong *)(param_1 + 0x4a940) = uVar6;
          *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
          if ((*(byte *)(param_1 + 0x48d88) < 9) &&
             ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
            *(ulong *)(param_1 + 0x4a940) = uVar6 | 0x80000000;
            *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
          }
          *(ulong *)(param_1 + 0x4a938) = uVar4 + 2;
          uVar7 = 0xffffffffbfc00380;
          if ((uVar4 & 0x400000) == 0) {
            uVar7 = 0xffffffff80000180;
          }
          *(undefined8 *)(param_1 + 0x48d90) = uVar7;
          *(undefined1 *)(param_1 + 0x48d88) = 6;
          *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
        }
      }
code_r0x01e80513:
      if ((uVar9 & 0x60) == 0x20) goto code_r0x01e80554;
code_r0x01e8051d:
      if ((uVar9 & 0x60) == 0x40) {
        uVar2 = *(uint *)(param_1 + 0x3030) | 0x20;
        goto code_r0x01e8055d;
      }
    }
    else {
      if (((uVar9 & 0x18) != 8) ||
         (uVar2 = *(uint *)(param_1 + 0x4af38) & 0xfffffffe, *(uint *)(param_1 + 0x4af38) = uVar2,
         (*(uint *)(param_1 + 0x4af3c) & uVar2) != 0)) goto code_r0x01e80513;
      *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
      if ((uVar9 & 0x60) != 0x20) goto code_r0x01e8051d;
code_r0x01e80554:
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffffdf;
code_r0x01e8055d:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    if ((uVar9 & 0x180) == 0x80) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffffbf;
code_r0x01e8058c:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x180) == 0x100) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x40;
      goto code_r0x01e8058c;
    }
    if ((uVar9 & 0x600) == 0x200) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffff7f;
code_r0x01e805bf:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x600) == 0x400) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x80;
      goto code_r0x01e805bf;
    }
    if ((uVar9 & 0x1800) == 0x800) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffeff;
code_r0x01e805f2:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x1800) == 0x1000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x100;
      goto code_r0x01e805f2;
    }
    if ((uVar9 & 0x6000) == 0x2000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffdff;
code_r0x01e80625:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x6000) == 0x4000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x200;
      goto code_r0x01e80625;
    }
    if ((uVar9 & 0x18000) == 0x8000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffffbff;
code_r0x01e80658:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x18000) == 0x10000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x400;
      goto code_r0x01e80658;
    }
    if ((uVar9 & 0x60000) == 0x20000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xfffff7ff;
code_r0x01e8068b:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x60000) == 0x40000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x800;
      goto code_r0x01e8068b;
    }
    if ((uVar9 & 0x180000) == 0x80000) {
      uVar2 = *(uint *)(param_1 + 0x3030) & 0xffffefff;
code_r0x01e806be:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x180000) == 0x100000) {
      uVar2 = *(uint *)(param_1 + 0x3030) | 0x1000;
      goto code_r0x01e806be;
    }
    uVar2 = *(uint *)(param_1 + 0x3030);
    if ((uVar9 & 0x600000) == 0x200000) {
      uVar2 = uVar2 & 0xffffdfff;
code_r0x01e806ee:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x600000) == 0x400000) {
      uVar2 = uVar2 | 0x2000;
      goto code_r0x01e806ee;
    }
    if ((uVar9 & 0x1800000) == 0x800000) {
      uVar2 = uVar2 & 0xffffbfff;
code_r0x01e80716:
      *(uint *)(param_1 + 0x3030) = uVar2;
    }
    else if ((uVar9 & 0x1800000) == 0x1000000) {
      uVar2 = uVar2 | 0x4000;
      goto code_r0x01e80716;
    }
    if (((uVar5 & 1) != 0) && ((uVar2 & 1) == 0)) {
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
        uVar4 = 0xffffffffffffffff;
        if ((*(char *)(param_1 + 0x499e0) != '\0') &&
           (uVar6 = *(ulong *)(param_1 + 0x499d8), uVar6 != 0xffffffffffffffff)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 0;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x499e8), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 1;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x499f8), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 2;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a08), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 3;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a18), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 4;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a28), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 5;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a38), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 6;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a48), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 7;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a58), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 8;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a68), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 9;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a78), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 10;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a88), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49a98), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49aa8), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
           (uVar6 = *(ulong *)(param_1 + 0x49ab8), uVar6 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar6;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
          uVar4 = uVar6;
        }
        if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
          *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
        }
        return;
      }
      *(undefined1 *)(param_1 + 0x8714) = 1;
    }
    return;
  default:
    if (uVar5 < 8) {
      *(uint *)(param_1 + 0x3020 + uVar6 * 4) = uVar9;
      return;
    }
    goto code_r0x01e802ca;
  case 7:
    *(undefined4 *)(param_1 + 0x303c) = 0;
    return;
  }
  uVar6 = 0x29;
  puStack_30 = &UNK_01e802ca;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_0067d67f,0x29,&UNK_040041e8);
code_r0x01e802ca:
  puStack_30 = &UNK_01e802df;
  (*(code *)PTR_DAT_0415a238)(uVar6,8,&UNK_04004158);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

