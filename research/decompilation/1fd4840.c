
void FUN_020d4840(long param_1,long param_2,ushort param_3,undefined8 param_4,ulong param_5)

{
  ulong uVar1;
  code *pcVar2;
  ulong uVar3;
  
  if ((short)param_3 < 0) {
    return;
  }
  uVar3 = param_2 << 0xf | (ulong)param_3;
  if ((!CARRY8(uVar3,param_5)) && (uVar3 + param_5 <= *(ulong *)(param_1 + 0x4b3a8))) {
    (*(code *)PTR_memcpy_0415a260)(uVar3 + *(long *)(param_1 + 0x4b3a0),param_4,param_5);
    *(undefined1 *)(param_1 + 0x4b3b0) = 1;
    *(long *)(param_1 + 0x49a98) = *(long *)(param_1 + 0x4a920) + *(long *)(param_1 + 0x48db0);
    *(undefined1 *)(param_1 + 0x49aa0) = 1;
    *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
    uVar3 = 0xffffffffffffffff;
    if ((*(char *)(param_1 + 0x499e0) != '\0') &&
       (uVar1 = *(ulong *)(param_1 + 0x499d8), uVar1 != 0xffffffffffffffff)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 0;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x499e8), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 1;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x499f8), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 2;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a08), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 3;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a18), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 4;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a28), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 5;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a38), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 6;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a48), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 7;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a58), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 8;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a68), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 9;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a78), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 10;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a88), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49a98), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49aa8), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
       (uVar1 = *(ulong *)(param_1 + 0x49ab8), uVar1 < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = uVar1;
      *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
      uVar3 = uVar1;
    }
    if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar3)) {
      *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
      *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
    }
    return;
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar3,uVar3 + param_5,*(ulong *)(param_1 + 0x4b3a8),&UNK_0401a838);
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

