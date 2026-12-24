
/* WARNING: Possible PIC construction at 0x01ebac7d: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01ebac82) */
/* WARNING: Removing unreachable block (ram,0x01ebaca6) */
/* WARNING: Removing unreachable block (ram,0x01ebacb5) */
/* WARNING: Removing unreachable block (ram,0x01ebacc3) */
/* WARNING: Removing unreachable block (ram,0x01ebacd3) */
/* WARNING: Removing unreachable block (ram,0x01ebada1) */
/* WARNING: Removing unreachable block (ram,0x01ebace0) */
/* WARNING: Removing unreachable block (ram,0x01ebad07) */
/* WARNING: Removing unreachable block (ram,0x01ebad13) */
/* WARNING: Removing unreachable block (ram,0x01ebad2d) */
/* WARNING: Removing unreachable block (ram,0x01ebad4b) */
/* WARNING: Removing unreachable block (ram,0x01ebad4f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01eba9f0(long param_1,uint param_2,uint param_3,uint param_4)

{
  code *pcVar1;
  undefined1 auVar2 [16];
  ulong uVar3;
  ulong uVar4;
  uint uVar6;
  uint uVar7;
  undefined1 auVar8 [16];
  undefined8 uStack_24;
  undefined4 uStack_1c;
  long lVar5;
  
  uVar7 = param_2 >> 2 & 0x3fff;
  uVar3 = (ulong)uVar7;
  if (uVar7 == 1) {
    uVar7 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x48724);
    *(uint *)(param_1 + 0x48724) = uVar7;
    if (uVar7 == 0) {
      return;
    }
    if ((*(byte *)(param_1 + 0x4872f) & 0x40) != 0) {
      uVar3 = *(ulong *)(param_1 + 0x48748);
      uVar4 = 0;
      if ((uVar3 != 0) && (*(char *)(param_1 + 0x499f0) != '\0')) {
        lVar5 = 0;
        if (*(ulong *)(param_1 + 0x4a920) <= *(ulong *)(param_1 + 0x499e8)) {
          lVar5 = *(ulong *)(param_1 + 0x499e8) - *(ulong *)(param_1 + 0x4a920);
        }
        uVar4 = lVar5 * *(long *)(param_1 + 0x48740);
        if ((uVar4 | uVar3) >> 0x20 == 0) {
          uVar4 = (uVar4 & 0xffffffff) / (uVar3 & 0xffffffff);
        }
        else {
          uVar4 = uVar4 / uVar3;
        }
        uVar4 = uVar4 & 0xfffffffffffffff8;
      }
      if (uVar4 < *(ulong *)(param_1 + 0x48768)) {
        func_0x01d19dc0(param_1,(*(long *)(param_1 + 0x48740) - *(ulong *)(param_1 + 0x48768)) +
                                *(long *)(param_1 + 0x48738));
        *(ulong *)(param_1 + 0x48768) = uVar4;
      }
    }
    uVar3 = *(long *)(param_1 + 0x48770) << 2;
    if (uVar3 != 0) {
      uVar7 = *(uint *)(param_1 + 0x4872c);
      auVar8._8_8_ = 0;
      auVar8._0_8_ = *(ulong *)(param_1 + 0x48720);
      auVar8 = vpand_avx(auVar8,_DAT_0032d780);
      uVar6 = auVar8._4_4_;
      uVar4 = *(long *)(param_1 + 0x48db0) * (ulong)uVar6;
      if ((uVar4 | uVar3) >> 0x20 == 0) {
        uVar4 = (uVar4 & 0xffffffff) / (uVar3 & 0xffffffff);
      }
      else {
        uVar4 = uVar4 / uVar3;
      }
      if ((uVar7 & 0x40000000) != 0) {
        auVar8 = vpmovzxdq_avx(auVar8);
        *(undefined1 (*) [16])(param_1 + 0x48750) = auVar8;
        *(ulong *)(param_1 + 0x48760) = uVar4;
        *(uint *)(param_1 + 0x4872c) = uVar7 | 0x80000000;
        return;
      }
      auVar2 = vpmovzxdq_avx(auVar8);
      *(undefined1 (*) [16])(param_1 + 0x48738) = auVar2;
      *(ulong *)(param_1 + 0x48748) = uVar4;
      *(uint *)(param_1 + 0x4872c) = uVar7 | 0x40000000;
      *(ulong *)(param_1 + 0x48768) = (ulong)uVar6;
      uVar7 = auVar8._0_4_;
      if (*(char *)(param_1 + 0x48778) == '\x01') {
        uVar7 = uVar7 + 0x2000;
        *(ulong *)(param_1 + 0x48738) = (ulong)uVar7;
      }
      *(bool *)(param_1 + 0x48778) = (uVar7 + uVar6 & 0x1fff) == 0;
      *(ulong *)(param_1 + 0x499e8) = uVar4 + *(long *)(param_1 + 0x4a920);
      *(undefined1 *)(param_1 + 0x499f0) = 1;
      *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
      uVar3 = 0xffffffffffffffff;
      if ((*(char *)(param_1 + 0x499e0) != '\0') &&
         (uVar4 = *(ulong *)(param_1 + 0x499d8), uVar4 != 0xffffffffffffffff)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 0;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x499e8), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 1;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x499f8), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 2;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a08), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 3;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a18), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 4;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a28), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 5;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a38), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 6;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a48), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 7;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a58), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 8;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a68), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 9;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a78), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 10;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a88), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49a98), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49aa8), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
         (uVar4 = *(ulong *)(param_1 + 0x49ab8), uVar4 < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = uVar4;
        *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
        uVar3 = uVar4;
      }
      if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar3)) {
        *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
        *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
      }
      return;
    }
  }
  else {
    if (uVar7 == 3) {
      uVar7 = *(uint *)(param_1 + 0x4af38) & 0xfffffffb;
      *(uint *)(param_1 + 0x4af38) = uVar7;
      if ((*(uint *)(param_1 + 0x4af3c) & uVar7) != 0) {
        return;
      }
      *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
      return;
    }
    if (uVar7 == 4) {
      uVar7 = *(uint *)(param_1 + 0x48730);
      param_3 = param_3 & param_4;
      if (uVar7 == param_3) {
LAB_01ebab69:
        *(uint *)(param_1 + 0x48730) = ~param_4 & uVar7 | param_3;
        return;
      }
      if (param_3 + 1 != 0) {
        uVar3 = *(ulong *)(param_1 + 0x4af78);
        if (uVar3 >> 0x20 == 0) {
          uVar3 = uVar3 & 0xffffffff;
        }
        uVar3 = uVar3 / (param_3 + 1);
        *(ulong *)(param_1 + 0x48770) = uVar3;
        if (*(long *)(param_1 + 0x4b260) != 0) {
          uStack_24 = 0x200008010;
          uStack_1c = (undefined4)uVar3;
          (*(code *)PTR_DAT_0415d588)(*(long *)(param_1 + 0x4b260),&uStack_24,0);
          uVar7 = *(uint *)(param_1 + 0x48730);
        }
        goto LAB_01ebab69;
      }
      goto LAB_01ebade8;
    }
    if (uVar7 < 6) {
      *(uint *)(param_1 + 0x48720 + uVar3 * 4) =
           param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x48720 + uVar3 * 4);
      return;
    }
    (*(code *)PTR_DAT_0415a238)(uVar3,6,&UNK_04005e28);
  }
  (*(code *)PTR_DAT_0415c2b0)(&UNK_04005e40);
LAB_01ebade8:
  (*(code *)PTR_DAT_0415c2b0)(&UNK_04005e10);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

