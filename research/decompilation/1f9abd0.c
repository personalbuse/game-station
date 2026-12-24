
ulong FUN_0209abd0(long param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  code *pcVar2;
  ulong in_RAX;
  ulong uVar3;
  ulong uVar4;
  uint uVar5;
  ulong uVar6;
  
  if ((param_2 & 0x2000) == 0) {
    uVar3 = (ulong)(param_2 & 0x1fff);
    uVar4 = uVar3 + 4;
    uVar6 = *(ulong *)(param_1 + 0x978);
    if (uVar4 <= uVar6) {
      uVar1 = *(undefined4 *)(*(long *)(param_1 + 0x970) + uVar3);
      uVar5 = param_3 & param_4 |
              ~param_4 &
              CONCAT13((char)uVar1,
                       CONCAT12((char)((uint)uVar1 >> 8),
                                CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      *(uint *)(*(long *)(param_1 + 0x970) + uVar3) =
           CONCAT13((char)uVar5,
                    CONCAT12((char)(uVar5 >> 8),
                             CONCAT11((char)(uVar5 >> 0x10),(char)(uVar5 >> 0x18))));
      return in_RAX;
    }
    uVar3 = (*(code *)PTR_DAT_0415a1e0)(uVar3,uVar4,uVar6,&UNK_04018ad0);
  }
  else {
    uVar4 = (ulong)(param_2 & 0xfff);
    uVar3 = uVar4 + 4;
    uVar6 = *(ulong *)(param_1 + 0x4b348);
    if (uVar3 <= uVar6) {
      uVar1 = *(undefined4 *)(*(long *)(param_1 + 0x4b340) + uVar4);
      uVar5 = param_3 & param_4 |
              ~param_4 &
              CONCAT13((char)uVar1,
                       CONCAT12((char)((uint)uVar1 >> 8),
                                CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      *(uint *)(*(long *)(param_1 + 0x4b340) + uVar4) =
           CONCAT13((char)uVar5,
                    CONCAT12((char)(uVar5 >> 8),
                             CONCAT11((char)(uVar5 >> 0x10),(char)(uVar5 >> 0x18))));
      *(undefined1 *)(param_1 + 0x4b350) = 1;
      *(long *)(param_1 + 0x49a98) = *(long *)(param_1 + 0x4a920) + *(long *)(param_1 + 0x48db0);
      *(undefined1 *)(param_1 + 0x49aa0) = 1;
      *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
      uVar4 = 0xffffffffffffffff;
      if ((*(char *)(param_1 + 0x499e0) != '\0') &&
         (uVar3 = *(ulong *)(param_1 + 0x499d8), uVar3 != 0xffffffffffffffff)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 0;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x499e8), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 1;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x499f8), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 2;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a08), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 3;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a18), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 4;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a28), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 5;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a38), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 6;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a48), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 7;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a58), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 8;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a68), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 9;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a78), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 10;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a88), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49a98), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49aa8), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
         (uVar3 = *(ulong *)(param_1 + 0x49ab8), uVar3 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar3;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
        uVar4 = uVar3;
      }
      if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
        *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
      }
      return uVar4;
    }
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar4,uVar3,uVar6,&UNK_04018ae8);
  pcVar2 = (code *)swi(3);
  uVar4 = (*pcVar2)();
  return uVar4;
}

