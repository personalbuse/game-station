
void FUN_0212f610(long param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  ulong uVar2;
  code *pcVar3;
  ulong uVar4;
  uint uVar5;
  
  uVar4 = (ulong)(param_2 & 0x7ff);
  if (0x7bf < uVar4) {
    if (uVar4 < 0x7fd) {
      uVar1 = *(undefined4 *)(param_1 + 0xa0 + uVar4);
      uVar5 = param_3 & param_4 |
              ~param_4 &
              CONCAT13((char)uVar1,
                       CONCAT12((char)((uint)uVar1 >> 8),
                                CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      *(uint *)(param_1 + 0xa0 + uVar4) =
           CONCAT13((char)uVar5,
                    CONCAT12((char)(uVar5 >> 8),
                             CONCAT11((char)(uVar5 >> 0x10),(char)(uVar5 >> 0x18))));
      *(undefined8 *)(param_1 + 0xa30) = 1;
      *(byte *)(param_1 + 0xa58) = *(byte *)(param_1 + 0xa58) | 3;
      *(long *)(param_1 + 0x499f8) = *(long *)(param_1 + 0x4a920) + 0xc80;
      *(undefined1 *)(param_1 + 0x49a00) = 1;
      *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
      uVar4 = 0xffffffffffffffff;
      if ((*(char *)(param_1 + 0x499e0) != '\0') &&
         (uVar2 = *(ulong *)(param_1 + 0x499d8), uVar2 != 0xffffffffffffffff)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 0;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x499e8), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 1;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x499f8), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 2;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a08), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 3;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a18), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 4;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a28), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 5;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a38), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 6;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a48), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 7;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a58), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 8;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a68), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 9;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a78), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 10;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a88), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49a98), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49aa8), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
         (uVar2 = *(ulong *)(param_1 + 0x49ab8), uVar2 < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = uVar2;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
        uVar4 = uVar2;
      }
      if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar4)) {
        *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
        *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
      }
      return;
    }
    (*(code *)PTR_DAT_0415a1e0)(uVar4 - 0x7c0,uVar4 - 0x7bc,0x40,&UNK_0401e4b0);
  }
  (*(code *)PTR_DAT_0415a6f0)(&UNK_003324d0,0x21,&UNK_0401e4c8);
  pcVar3 = (code *)swi(3);
  (*pcVar3)();
  return;
}

