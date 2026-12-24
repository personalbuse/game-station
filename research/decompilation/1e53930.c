
/* WARNING: Possible PIC construction at 0x01f53a82: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01f53a87) */
/* WARNING: Removing unreachable block (ram,0x01f53ac4) */
/* WARNING: Removing unreachable block (ram,0x01f53ac8) */
/* WARNING: Removing unreachable block (ram,0x01f53acb) */
/* WARNING: Removing unreachable block (ram,0x01f53acf) */
/* WARNING: Removing unreachable block (ram,0x01f53ad7) */
/* WARNING: Removing unreachable block (ram,0x01f53afc) */
/* WARNING: Removing unreachable block (ram,0x01f53af5) */
/* WARNING: Removing unreachable block (ram,0x01f53b00) */
/* WARNING: Removing unreachable block (ram,0x01f53b15) */
/* WARNING: Removing unreachable block (ram,0x01f53b19) */
/* WARNING: Removing unreachable block (ram,0x01f53b1e) */
/* WARNING: Removing unreachable block (ram,0x01f53b27) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01f53930(long param_1,ulong param_2)

{
  long lVar1;
  code *pcVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  bool bVar10;
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  
  uVar7 = 0;
  uVar6 = *(ulong *)(param_1 + 0x49a08) - param_2;
  if (*(ulong *)(param_1 + 0x49a08) < param_2) {
    uVar6 = uVar7;
  }
  uVar5 = *(ulong *)(param_1 + 0x4af88) - uVar6;
  if (*(ulong *)(param_1 + 0x4af88) < uVar6) {
    uVar5 = uVar7;
  }
  auVar11._8_8_ = 0;
  auVar11._0_8_ = uVar5;
  auVar12._8_8_ = 0;
  auVar12._0_8_ = _DAT_00328290;
  auVar11 = vpunpckldq_avx(auVar11,auVar12);
  auVar4 = vsubpd_avx(auVar11,_DAT_00326090);
  auVar3 = vshufpd_avx(auVar4,auVar4,1);
  uVar6 = *(ulong *)(param_1 + 0x48db0);
  auVar13._8_8_ = 0;
  auVar13._0_8_ = uVar6;
  auVar11 = vpunpckldq_avx(auVar13,auVar12);
  auVar12 = vsubpd_avx(auVar11,_DAT_00326090);
  auVar11 = vshufpd_avx(auVar12,auVar12,1);
  *(double *)(param_1 + 0x4af98) =
       (auVar3._0_8_ + auVar4._0_8_) / (auVar11._0_8_ + auVar12._0_8_) +
       *(double *)(param_1 + 0x4af98);
  lVar1 = *(long *)(param_1 + 0x4af80);
  uVar8 = (ulong)(*(uint *)(param_1 + 0x4af58) & 0x3ff);
  bVar10 = (*(byte *)(param_1 + 0x4af40) & 3) != 0;
  uVar9 = *(ulong *)(param_1 + 0x4af90) ^ 1;
  uVar5 = uVar8 + 1;
  if (uVar8 == 0 || !bVar10) {
    uVar9 = uVar7;
    uVar5 = uVar7;
  }
  *(ulong *)(param_1 + 0x4af80) = uVar5;
  if (lVar1 == 0) {
    uVar9 = 0;
  }
  *(ulong *)(param_1 + 0x4af90) = uVar9;
  if (uVar8 != 0 && bVar10) {
    uVar7 = *(long *)(param_1 + 0x4af78) * 2;
    if (uVar7 == 0) {
      (*(code *)PTR_DAT_0415c2b0)(&UNK_0400d218);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    uVar6 = uVar6 * (((*(uint *)(param_1 + 0x4af5c) & 0xfff) + 1) * (int)(uVar8 + 1));
    uVar5 = uVar6 | uVar7;
  }
  else {
    uVar7 = 0x3c;
    uVar5 = uVar6;
    if (*(char *)(param_1 + 0xa2e) != '\0') {
      uVar7 = 0x32;
    }
  }
  if (uVar5 >> 0x20 == 0) {
    uVar6 = (uVar6 & 0xffffffff) / (uVar7 & 0xffffffff);
  }
  else {
    uVar6 = uVar6 / uVar7;
  }
  *(ulong *)(param_1 + 0x4af88) = uVar6;
  *(ulong *)(param_1 + 0x49a08) = uVar6 + param_2;
  *(undefined1 *)(param_1 + 0x49a10) = 1;
  *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
  uVar6 = 0xffffffffffffffff;
  if ((*(char *)(param_1 + 0x499e0) != '\0') &&
     (uVar7 = *(ulong *)(param_1 + 0x499d8), uVar7 != 0xffffffffffffffff)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x499e8), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 1;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x499f8), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 2;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a08), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 3;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a18), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 4;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a28), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 5;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a38), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 6;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a48), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 7;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a58), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 8;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a68), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 9;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a78), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 10;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a88), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a98), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49aa8), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49ab8), uVar7 < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
    uVar6 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar6)) {
    *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
    *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
  }
  return;
}

