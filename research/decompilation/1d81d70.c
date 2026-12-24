
/* WARNING: Possible PIC construction at 0x01e81f8f: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01e81f94) */
/* WARNING: Type propagation algorithm not settling */

void FUN_01e81d70(long param_1,uint param_2,uint param_3,uint param_4)

{
  ulong uVar1;
  code *pcVar2;
  long lVar3;
  ulong uVar4;
  long lVar5;
  uint uVar6;
  
  uVar6 = param_2 >> 2 & 0x3fff;
  uVar4 = (ulong)uVar6;
  switch(uVar4) {
  case 0:
    if ((*(uint *)(param_1 + 0x4b59c) & 0x400) == 0) {
      *(uint *)(param_1 + 0x4b590) =
           param_3 & param_4 & 0xfffff8 | ~param_4 & *(uint *)(param_1 + 0x4b590);
    }
    *(uint *)(param_1 + 0x4b59c) = *(uint *)(param_1 + 0x4b59c) | 0x400;
    break;
  case 1:
    *(uint *)(param_1 + 0x4b594) =
         param_3 & param_4 & 0xfffff8 | ~param_4 & *(uint *)(param_1 + 0x4b594);
    uVar6 = *(uint *)(param_1 + 0x4b59c);
    if ((uVar6 & 0x400) != 0) {
      *(undefined4 *)(param_1 + 0x4b598) = *(undefined4 *)(param_1 + 0x4b590);
      uVar6 = uVar6 & 0xfffffbff;
      *(uint *)(param_1 + 0x4b59c) = uVar6;
    }
    if ((uVar6 & 2) == 0) {
      uVar4 = 0;
      if (*(char *)(param_1 + 0x86f8) != '\0') {
        uVar4 = (ulong)(*(long *)(param_1 + 0x46e0) * 3) >> 1;
      }
      lVar5 = uVar4 + *(long *)(param_1 + 0x4a920);
      lVar3 = (*(code *)PTR_DAT_0415f528)(lVar5);
      *(uint *)(param_1 + 0x4b59c) = uVar6 | 0x28;
      *(undefined4 *)(param_1 + 0x4b5a8) = 0xffffff;
      if (lVar3 != 0) {
        *(uint *)(param_1 + 0x4b59c) = uVar6 | 0x68;
        *(long *)(param_1 + 0x49a28) = lVar5 + lVar3;
        *(undefined1 *)(param_1 + 0x49a30) = 1;
code_r0x01ec0150:
        *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
        uVar4 = 0xffffffffffffffff;
        if ((*(char *)(param_1 + 0x499e0) != '\0') &&
           (uVar1 = *(ulong *)(param_1 + 0x499d8), uVar1 != 0xffffffffffffffff)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 0;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x499e8), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 1;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x499f8), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 2;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a08), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 3;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a18), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 4;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a28), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 5;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a38), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 6;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a48), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 7;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a58), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 8;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a68), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 9;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a78), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 10;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a88), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49a98), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49aa8), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
           (uVar1 = *(ulong *)(param_1 + 0x49ab8), uVar1 < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = uVar1;
          *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
          uVar4 = uVar1;
        }
        if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar4)) {
          *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
          *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
        }
        return;
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x4b5c4) = 1;
    }
    break;
  case 2:
  case 4:
  case 5:
  case 6:
  case 7:
    break;
  case 3:
    param_4 = param_4 & param_3;
    if ((param_4 & 1) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xfe;
    }
    if ((param_4 & 2) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 1;
    }
    if ((param_4 & 4) != 0) {
      uVar6 = *(uint *)(param_1 + 0x4b59c) & 0xfffffffd;
      *(uint *)(param_1 + 0x4b59c) = uVar6;
      if (*(char *)(param_1 + 0x4b5c4) != '\0') {
        uVar4 = 0;
        if (*(char *)(param_1 + 0x86f8) != '\0') {
          uVar4 = (ulong)(*(long *)(param_1 + 0x46e0) * 3) >> 1;
        }
        lVar5 = uVar4 + *(long *)(param_1 + 0x4a920);
        lVar3 = (*(code *)PTR_DAT_0415f528)(lVar5);
        *(uint *)(param_1 + 0x4b59c) = uVar6 | 0x28;
        *(undefined4 *)(param_1 + 0x4b5a8) = 0xffffff;
        if (lVar3 != 0) {
          *(uint *)(param_1 + 0x4b59c) = uVar6 | 0x68;
          *(long *)(param_1 + 0x49a28) = lVar5 + lVar3;
          *(undefined1 *)(param_1 + 0x49a30) = 1;
          goto code_r0x01ec0150;
        }
        *(undefined1 *)(param_1 + 0x4b5c4) = 0;
      }
    }
    if ((param_4 & 8) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 2;
    }
    if ((param_4 & 0x10) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xfb;
    }
    if ((param_4 & 0x20) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 4;
    }
    if ((param_4 & 0x40) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xef;
      *(undefined4 *)(param_1 + 0x4b5ac) = 0;
    }
    if ((char)param_4 < '\0') {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xdf;
      *(undefined4 *)(param_1 + 0x4b5a8) = 0;
    }
    if ((param_4 & 0x100) != 0) {
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) & 0xbf;
      *(undefined4 *)(param_1 + 0x4b5a4) = 0;
    }
    if ((param_4 & 0x200) != 0) {
      *(undefined4 *)(param_1 + 0x4b5a0) = 0;
    }
    break;
  default:
    if (7 < uVar6) {
      (*(code *)PTR_DAT_0415a238)(uVar4,8,&UNK_040042d8);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    *(uint *)(param_1 + 0x4b590 + uVar4 * 4) =
         param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x4b590 + uVar4 * 4);
  }
  return;
}

