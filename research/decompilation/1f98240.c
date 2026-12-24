
/* WARNING: Removing unreachable block (ram,0x02098416) */

void FUN_02098240(long param_1,long param_2,long param_3)

{
  ulong uVar1;
  code *pcVar2;
  undefined1 auVar3 [16];
  char cVar4;
  bool bVar5;
  undefined4 uVar6;
  byte bVar7;
  long lVar8;
  long lVar9;
  undefined1 auVar10 [12];
  long lStack_1f0;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 uStack_1e0;
  undefined8 uStack_1d8;
  undefined *puStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  long lStack_1b0;
  long *plStack_1a8;
  undefined *puStack_1a0;
  ulong uStack_198;
  undefined1 uStack_190;
  undefined4 uStack_18c;
  
  lVar8 = param_2 - *(long *)(param_1 + 0x30);
  *(long *)(param_1 + 0x30) = param_2;
  if ((0 < lVar8) && (bVar7 = *(byte *)(param_1 + 0x4d), (bVar7 & 0x40) == 0)) {
    lVar9 = lVar8 + (ulong)*(byte *)(param_1 + 0x49) + (ulong)*(byte *)(param_1 + 0x4a) * 0x3c +
            (ulong)*(byte *)(param_1 + 0x4b) * 0xe10;
    cVar4 = (char)(lVar9 / 0x3c);
    *(char *)(param_1 + 0x49) = (char)lVar9 + cVar4 * -0x3c;
    auVar3 = SEXT816(lVar9 / 0x3c) * ZEXT816(0x8888888888888889);
    *(char *)(param_1 + 0x4a) = cVar4 + ((char)(auVar3._8_4_ >> 5) - (auVar3[0xf] >> 7)) * -0x3c;
    lVar8 = lVar9 / 0xe10;
    *(char *)(param_1 + 0x4b) =
         (char)lVar8 +
         ((char)((uint)((int)(lVar8 / 6) + (int)(lVar8 >> 0x3f)) >> 2) - (char)(lVar8 >> 0x3f)) *
         -0x18;
    lVar8 = (ulong)*(byte *)(param_1 + 0x4c) + (ulong)((bVar7 & 1) << 8) + lVar9 / 0x15180;
    *(char *)(param_1 + 0x4c) = (char)lVar8;
    bVar7 = (byte)((ulong)lVar8 >> 8) & 1 | bVar7 & 0xbe;
    *(byte *)(param_1 + 0x4d) = bVar7;
    if (0x1ff < lVar8) {
      *(byte *)(param_1 + 0x4d) = bVar7 | 0x80;
    }
  }
  uStack_1c0 = 0x101000100;
  uStack_1c8 = 0x1b600000000;
  uVar1 = *(ulong *)(param_3 + 0x10);
  lStack_1b0 = param_3;
  if (uVar1 < 0x180) {
    (*(code *)PTR_memcpy_0415a260)(&plStack_1a8,*(undefined8 *)(param_3 + 8),uVar1);
    *(undefined1 *)((long)&plStack_1a8 + uVar1) = 0;
    (*(code *)PTR_DAT_0415ae00)(&lStack_1f0,&plStack_1a8,uVar1 + 1);
    if ((int)lStack_1f0 == 1) {
      puStack_1d0 = &UNK_040e7b10;
      uStack_1d8 = CONCAT44(uStack_1d8._4_4_,1);
      goto LAB_02098433;
    }
    func_0x031c1750(&uStack_1d8,CONCAT44(uStack_1e4,uStack_1e8),&uStack_1c8);
    lVar8 = uStack_1d8;
  }
  else {
    func_0x0319fcd0(&uStack_1d8,*(undefined8 *)(param_3 + 8),uVar1,&uStack_1c8);
    lVar8 = uStack_1d8;
  }
  bVar5 = (char)uStack_1d8 != '\0';
  uStack_1d8 = lVar8;
  if (bVar5) {
LAB_02098433:
    if ((1 < ((uint)puStack_1d0 & 3) - 2) && (((ulong)puStack_1d0 & 3) != 0)) {
      (**(code **)(puStack_1d0 + 0x17))(puStack_1d0 + -1);
    }
    plStack_1a8 = &lStack_1b0;
    puStack_1a0 = &UNK_01f567f0;
    (*(code *)PTR_DAT_0415deb8)(&UNK_003bb1c0,&plStack_1a8);
    return;
  }
  uStack_1d8._4_4_ = (undefined4)((ulong)lVar8 >> 0x20);
  uVar6 = uStack_1d8._4_4_;
  lVar8 = (*(code *)PTR_DAT_0415a1f8)(0x2000,1);
  if (lVar8 == 0) {
    (*(code *)PTR_DAT_0415a1e8)(1,0x2000);
  }
  else {
    plStack_1a8 = (long *)0x2000;
    uStack_198 = 0;
    uStack_190 = 0;
    uStack_18c = uVar6;
    uVar1 = *(ulong *)(param_1 + 0x28);
    puStack_1a0 = (undefined *)lVar8;
    if (uVar1 < 0x2000) {
      (*(code *)PTR_memcpy_0415a260)(lVar8,*(undefined8 *)(param_1 + 0x20),uVar1);
      uStack_198 = uVar1;
    }
    else {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,*(undefined8 *)(param_1 + 0x20),uVar1);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040187b8);
        goto LAB_02098b86;
      }
    }
    if ((*(ulong *)(param_1 + 0x10) < 0x148) ||
       (*(char *)(*(long *)(param_1 + 8) + 0x147) != '\x10')) {
LAB_02098767:
      func_0x0204d010(&plStack_1a8);
      return;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x49));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040187d0);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x49);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4a));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040187e8);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4a);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4b));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018800);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4b);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4c));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018818);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4c);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4d));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018830);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4d);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4e));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018848);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4e);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x4f));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018860);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x4f);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x50));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018878);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x50);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x51));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_04018890);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x51);
      uStack_198 = uStack_198 + 4;
    }
    uStack_1d8 = CONCAT44(uStack_1d8._4_4_,(uint)*(byte *)(param_1 + 0x52));
    if ((long)plStack_1a8 - uStack_198 < 5) {
      lVar8 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,4);
      if (lVar8 != 0) {
        lStack_1f0 = lVar8;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040188a8);
        goto LAB_02098b86;
      }
    }
    else {
      *(uint *)((long)puStack_1a0 + uStack_198) = (uint)*(byte *)(param_1 + 0x52);
      uStack_198 = uStack_198 + 4;
    }
    auVar10 = func_0x031a9670(0);
    uStack_1c8 = auVar10._0_8_;
    uStack_1c0 = CONCAT44(uStack_1c0._4_4_,auVar10._8_4_);
    uStack_1d8 = 0;
    puStack_1d0 = (undefined *)((ulong)puStack_1d0 & 0xffffffff00000000);
    func_0x031a95b0(&lStack_1f0,&uStack_1c8,&uStack_1d8);
    lVar8 = CONCAT44(uStack_1e4,uStack_1e8);
    if ((int)lStack_1f0 == 1) {
      uStack_1e8 = uStack_1e0;
      lStack_1f0 = lVar8;
      (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_040182f8,&UNK_040188c0);
    }
    else {
      uStack_1d8 = param_2 + *(long *)(param_1 + 0x38);
      if (lVar8 <= uStack_1d8) {
        uStack_1d8 = lVar8;
      }
      if ((long)plStack_1a8 - uStack_198 < 9) {
        lStack_1f0 = (*(code *)PTR_DAT_0415fd70)(&plStack_1a8,&uStack_1d8,8);
        if (lStack_1f0 != 0) {
          (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040188d8);
          goto LAB_02098b86;
        }
      }
      else {
        *(long *)((long)puStack_1a0 + uStack_198) = uStack_1d8;
        uStack_198 = uStack_198 + 8;
      }
      lStack_1f0 = func_0x02129170(&plStack_1a8);
      if (lStack_1f0 == 0) goto LAB_02098767;
      (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&lStack_1f0,&UNK_04018378,&UNK_040188f0);
    }
  }
LAB_02098b86:
                    /* WARNING: Does not return */
  pcVar2 = (code *)invalidInstructionException();
  (*pcVar2)();
}

