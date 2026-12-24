
/* WARNING: Removing unreachable block (ram,0x0219ce76) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01f52110(long param_1)

{
  long *plVar1;
  undefined8 *puVar2;
  undefined1 uVar3;
  code *pcVar4;
  double dVar5;
  undefined1 auVar6 [16];
  undefined1 (*pauVar7) [16];
  byte bVar8;
  char cVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  long lVar13;
  undefined1 (*pauVar14) [16];
  ulong uVar15;
  undefined1 *puVar16;
  undefined1 (*pauVar17) [16];
  undefined8 uVar18;
  ulong uVar19;
  long lVar20;
  uint extraout_EDX;
  uint extraout_EDX_00;
  ulong uVar21;
  undefined *puVar22;
  undefined1 (*unaff_RBX) [16];
  undefined1 (*pauVar23) [16];
  long lVar24;
  ulong uVar25;
  ulong uVar26;
  uint uVar27;
  uint uVar28;
  undefined1 (*unaff_R12) [16];
  undefined1 (*pauVar29) [16];
  undefined *puVar30;
  undefined1 (*unaff_R14) [16];
  undefined1 (*unaff_R15) [16];
  char *pcVar31;
  bool bVar32;
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar42 [12];
  undefined1 (*pauStack_160) [16];
  undefined1 (*pauStack_158) [16];
  undefined *puStack_150;
  ulong uStack_130;
  undefined1 (*pauStack_128) [16];
  undefined1 (*pauStack_120) [16];
  undefined1 (*pauStack_118) [16];
  undefined1 (*pauStack_110) [16];
  undefined1 (*pauStack_108) [16];
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined7 uStack_f0;
  byte bStack_e9;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  double dStack_c8;
  undefined1 (*pauStack_b8) [16];
  undefined1 (*pauStack_b0) [16];
  undefined1 (*pauStack_a8) [16];
  undefined1 (*pauStack_a0) [16];
  undefined1 (*pauStack_98) [16];
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined *puStack_60;
  double dStack_58;
  undefined8 uStack_50;
  char *pcStack_48;
  ulong uStack_40;
  double dStack_38;
  
  if (*(long *)(param_1 + 0xd30) != -1) {
    uVar21 = *(ulong *)(param_1 + 0xf78);
    if (uVar21 == 0) {
      lVar13 = 0;
      lVar24 = *(long *)(param_1 + 0xf68);
    }
    else {
      uVar15 = *(ulong *)(param_1 + 0xf60);
      uVar19 = 0;
      if (uVar15 <= *(ulong *)(param_1 + 0xf70)) {
        uVar19 = uVar15;
      }
      uVar19 = *(ulong *)(param_1 + 0xf70) - uVar19;
      lVar13 = uVar21 - (uVar15 - uVar19);
      if (uVar21 < uVar15 - uVar19 || lVar13 == 0) {
        uVar15 = uVar21 + uVar19;
        lVar13 = 0;
        lVar24 = *(long *)(param_1 + 0xf68);
      }
      else {
        lVar13 = lVar13 * 0x18;
        lVar24 = *(long *)(param_1 + 0xf68);
      }
      if (uVar19 != uVar15) {
        lVar20 = uVar19 * 0x18;
        do {
          if (-1 < *(long *)(lVar24 + lVar20)) goto LAB_01f52359;
          lVar20 = lVar20 + 0x18;
        } while (uVar15 * 0x18 != lVar20);
      }
    }
    if (lVar13 != 0) {
      lVar20 = 0;
      do {
        if (-1 < *(long *)(lVar24 + lVar20)) {
LAB_01f52359:
          auVar41 = func_0x0219ced0(param_1);
          puVar22 = (undefined *)(auVar41._8_8_ & 0xffffffff);
          if ((auVar41._0_8_ & 1) == 0) goto LAB_01f52781;
          *(undefined4 *)(param_1 + 0x4b438) = 0xffffffff;
          goto LAB_01f52781;
        }
        lVar20 = lVar20 + 0x18;
      } while (lVar13 != lVar20);
    }
  }
  (*(code *)PTR_DAT_0415f950)(4,*(undefined4 *)(param_1 + 0x4af90));
  (*(code *)PTR_DAT_0415f920)();
  auVar41 = func_0x0219ced0(param_1);
  puVar22 = (undefined *)(auVar41._8_8_ & 0xffffffff);
  if ((auVar41._0_8_ & 1) != 0) {
    *(undefined4 *)(param_1 + 0x4b438) = 0xffffffff;
  }
  unaff_RBX = *(undefined1 (**) [16])(param_1 + 0x4b440);
  uVar21 = *(ulong *)(param_1 + 0x4b448);
  if (unaff_RBX != (undefined1 (*) [16])0x0) {
    if ((uVar21 | (ulong)unaff_RBX) >> 0x20 == 0) {
      uVar21 = (uVar21 & 0xffffffff) % ((ulong)unaff_RBX & 0xffffffff);
    }
    else {
      uVar21 = uVar21 % (ulong)unaff_RBX;
    }
  }
  if (uVar21 != 0) goto LAB_01f526af;
  if (*(char *)(param_1 + 0x4b450) == '\0') goto LAB_01f526af;
  auVar41._8_8_ = 0;
  auVar41._0_8_ = *(ulong *)(param_1 + 0x4af88);
  auVar35._8_8_ = 0;
  auVar35._0_8_ = _DAT_00328290;
  auVar41 = vunpcklps_avx(auVar41,auVar35);
  auVar6 = vsubpd_avx(auVar41,_DAT_00326090);
  auVar41 = vshufpd_avx(auVar6,auVar6,1);
  auVar39._8_8_ = 0;
  auVar39._0_8_ = *(ulong *)(param_1 + 0x48db0);
  auVar33 = vunpcklps_avx(auVar39,auVar35);
  auVar39 = vsubpd_avx(auVar33,_DAT_00326090);
  auVar33 = vshufpd_avx(auVar39,auVar39,1);
  pcStack_48 = (char *)((auVar41._0_8_ + auVar6._0_8_) / (auVar33._0_8_ + auVar39._0_8_));
  auVar33._8_8_ = 0;
  auVar33._0_8_ = unaff_RBX;
  auVar41 = vpunpckldq_avx(auVar33,auVar35);
  auVar33 = vsubpd_avx(auVar41,_DAT_00326090);
  auVar41 = vshufpd_avx(auVar33,auVar33,1);
  auVar41 = func_0x01f3be90((double)pcStack_48 * (auVar41._0_8_ + auVar33._0_8_));
  unaff_R15 = auVar41._0_8_;
  unaff_R14 = (undefined1 (*) [16])(auVar41._8_8_ & 0xffffffff);
  pauVar23 = unaff_RBX;
  if (*(long *)(param_1 + 0xd30) == -1) goto LAB_01f5239a;
  uVar28 = *(uint *)(param_1 + 0xefc);
  if ((int)uVar28 < 1) {
    if ((int)uVar28 < 0) goto LAB_01f5351e;
    goto LAB_01f5239a;
  }
  uVar27 = 2;
  if (uVar28 < 2) {
    uVar27 = uVar28;
  }
  dVar5 = (double)(int)uVar27 * _DAT_003f15d0;
LAB_01f52311:
  auVar36._8_8_ = 0;
  auVar36._0_8_ = unaff_R15;
  auVar6._8_8_ = _UNK_00328298;
  auVar6._0_8_ = _DAT_00328290;
  auVar41 = vpunpckldq_avx(auVar36,auVar6);
  auVar33 = vsubpd_avx(auVar41,_DAT_00326090);
  auVar41 = vshufpd_avx(auVar33,auVar33,1);
  auVar41 = func_0x01f3be90(((double)(int)unaff_R14 / _DAT_003f0db8 + auVar41._0_8_ + auVar33._0_8_)
                            * (dVar5 + _DAT_003f1c28));
  unaff_R15 = auVar41._0_8_;
  unaff_R14 = (undefined1 (*) [16])(auVar41._8_8_ & 0xffffffff);
  pauVar23 = unaff_RBX;
LAB_01f5239a:
  auVar42 = func_0x031a9670(1);
  uVar27 = auVar42._8_4_;
  pauVar29 = auVar42._0_8_;
  uVar28 = *(uint *)(param_1 + 0x4b438);
  uVar21 = (ulong)uVar28;
  iVar12 = (int)unaff_R14;
  if (uVar28 == 0xffffffff) {
    pauVar14 = (undefined1 (*) [16])(*unaff_R15 + (long)*pauVar29);
    if ((long)unaff_R15 < 0 != SCARRY8((long)pauVar29,(long)unaff_R15)) {
LAB_01f536f1:
      (*(code *)PTR_DAT_0415a990)(&UNK_01126d6e,0x28,&UNK_0400d1b8);
LAB_01f5370a:
      uVar18 = (*(code *)PTR_DAT_0415a1e8)(4,0x30);
      pauVar23 = pauStack_b8;
      LOCK();
      *(long *)*pauStack_b8 = *(long *)*pauStack_b8 + -1;
      UNLOCK();
      if (*(long *)*pauVar23 == 0) {
        (*(code *)PTR_DAT_0415d6e8)(&pauStack_b8);
      }
      func_0x03fdfb90(uVar18);
      (*(code *)PTR_DAT_0415a198)(pauStack_120);
      uVar18 = func_0x03fdfb90(uVar18);
      if ((1 < ((uint)pauStack_160 & 3) - 2) && (((ulong)pauStack_160 & 3) != 0)) {
        (**(code **)(pauStack_160[1] + 7))(pauStack_160[-1] + 0xf);
      }
      func_0x01fe1b90(&pauStack_b8);
      func_0x03fdfb90(uVar18);
      (*(code *)PTR_DAT_0415a2d0)();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    uVar27 = uVar27 + iVar12;
    unaff_R12 = (undefined1 (*) [16])(ulong)uVar27;
    iVar11 = -1;
    if (999999999 < uVar27) {
      if (SCARRY8((long)pauVar14,1)) goto LAB_01f536f1;
      unaff_R12 = (undefined1 (*) [16])(ulong)(uVar27 + 0xc4653600);
      pauVar14 = (undefined1 (*) [16])(*pauVar14 + 1);
    }
LAB_01f5255f:
    *(undefined1 (**) [16])(param_1 + 0x4b430) = pauVar14;
    *(int *)(param_1 + 0x4b438) = (int)unaff_R12;
    auVar42 = func_0x031a9670(1);
    pauStack_158 = auVar42._0_8_;
    puStack_150 = (undefined *)CONCAT44(puStack_150._4_4_,auVar42._8_4_);
    pauStack_128 = *(undefined1 (**) [16])(param_1 + 0x4b410);
    pauStack_120 = (undefined1 (*) [16])
                   CONCAT44(pauStack_120._4_4_,*(undefined4 *)(param_1 + 0x4b418));
    func_0x031a95b0(&pauStack_b8,&pauStack_158,&pauStack_128);
    if ((((char)pauStack_b8 == '\0') && (pauStack_b0 != (undefined1 (*) [16])0x0)) &&
       ((pauStack_b0 != (undefined1 (*) [16])0x1 || ((int)pauStack_a8 != 0)))) {
      if (iVar11 != -1) {
        uVar21 = *(ulong *)(param_1 + 0x4b420);
        if (((uVar21 != 0) || ((undefined1 (*) [16])0x2 < pauVar23)) ||
           (lVar24 = 1, *(int *)(param_1 + 0x4b428) != 0)) {
          auVar42 = func_0x01f3be90(pcStack_48);
          bVar32 = auVar42._0_8_ < uVar21;
          if (uVar21 == auVar42._0_8_) {
            bVar32 = auVar42._8_4_ < *(uint *)(param_1 + 0x4b428);
          }
          if ((pauVar23 < (undefined1 (*) [16])0x2) || (lVar24 = -1, !bVar32)) goto LAB_01f5267e;
        }
        *(undefined1 **)(param_1 + 0x4b440) = *pauVar23 + lVar24;
        *(undefined4 *)(param_1 + 0x4b438) = 0xffffffff;
      }
LAB_01f5267e:
      *(undefined8 *)(param_1 + 0x4b420) = 1;
      *(undefined4 *)(param_1 + 0x4b428) = 0;
      auVar42 = func_0x031a9670(1);
      *(undefined1 (*) [12])(param_1 + 0x4b410) = auVar42;
    }
LAB_01f526af:
    (*(code *)PTR_DAT_0415f928)();
    *(long *)(param_1 + 0x4b448) = *(long *)(param_1 + 0x4b448) + 1;
    unaff_RBX = *(undefined1 (**) [16])(param_1 + 0x4b498);
    if (unaff_RBX == (undefined1 (*) [16])0x0) {
      (*(code *)PTR_DAT_0415a200)(&UNK_0400d1e8);
      goto LAB_01f536a3;
    }
    uVar21 = *(ulong *)unaff_RBX[0x1c];
    do {
      if ((uVar21 & 1) != 0) goto LAB_01f52781;
      if (uVar21 == 0xfffffffffffffffe) {
        (*(code *)PTR_DAT_0415ac68)();
LAB_01f53607:
        pauVar17 = (undefined1 (*) [16])
                   (*(code *)PTR_DAT_0415a990)(&UNK_01126d6e,0x28,&UNK_040e8ab8);
        pauVar14 = unaff_RBX;
        pauVar7 = unaff_R15;
LAB_01f53657:
        pauStack_98 = pauVar7;
        pauStack_a8 = pauVar14;
        pauStack_128 = (undefined1 (*) [16])(*unaff_R14 + 1);
        pauStack_120 = unaff_R12;
        pauStack_118 = unaff_R14;
        pauStack_110 = pauVar17;
        (*(code *)PTR_DAT_0415a318)(&UNK_00c8fd31,0x2b,&pauStack_128,&UNK_040242e8,&UNK_04024cc0);
        goto LAB_01f536ef;
      }
      LOCK();
      uVar15 = *(ulong *)unaff_RBX[0x1c];
      bVar32 = uVar21 == uVar15;
      if (bVar32) {
        *(ulong *)unaff_RBX[0x1c] = uVar21 + 2;
        uVar15 = uVar21;
      }
      UNLOCK();
      uVar21 = uVar15;
    } while (!bVar32);
    unaff_R15 = (undefined1 (*) [16])0x1;
    LOCK();
    plVar1 = (long *)(unaff_RBX[8] + 8);
    lVar24 = *plVar1;
    *plVar1 = *plVar1 + 1;
    UNLOCK();
    lVar13 = func_0x0225c770(unaff_RBX + 8,lVar24);
    uVar21 = (ulong)((uint)lVar24 & 0x1f);
    *(undefined1 *)(lVar13 + 0x20 + uVar21) = 1;
    LOCK();
    *(ulong *)(lVar13 + 0x10) = *(ulong *)(lVar13 + 0x10) | 1L << uVar21;
    UNLOCK();
    uVar21 = *(ulong *)unaff_RBX[0x11];
    do {
      LOCK();
      uVar15 = *(ulong *)unaff_RBX[0x11];
      bVar32 = uVar21 == uVar15;
      if (bVar32) {
        *(ulong *)unaff_RBX[0x11] = uVar21 | 2;
        uVar15 = uVar21;
      }
      UNLOCK();
      uVar21 = uVar15;
    } while (!bVar32);
    if (uVar15 == 0) {
      lVar24 = *(long *)unaff_RBX[0x10];
      uVar18 = *(undefined8 *)(unaff_RBX[0x10] + 8);
      *(undefined8 *)unaff_RBX[0x10] = 0;
      LOCK();
      *(undefined8 *)unaff_RBX[0x11] = 0;
      UNLOCK();
      if (lVar24 != 0) {
        (**(code **)(lVar24 + 8))(uVar18);
      }
    }
LAB_01f52781:
    pauVar23 = (undefined1 (*) [16])(param_1 + 0xd30);
    lVar24 = *(long *)(param_1 + 0xd30);
    if (((*(char *)(param_1 + 0x4af28) == '\x01') && (lVar24 == -1)) &&
       (*(long *)(param_1 + 0x4b568) == -1)) {
      if ((*(char *)(param_1 + 0x4b1eb) == '\0') ||
         (*(double *)(param_1 + 0x4af98) - *(double *)(param_1 + 0x4b458) <= _DAT_003f1c28)) {
        if (*(char *)(param_1 + 0x4b478) != '\0') {
          bVar8 = 0;
          goto LAB_01f527fa;
        }
        if (((*(byte *)(param_1 + 0x4b479) | *(byte *)(param_1 + 0x4b47a)) & 1) != 0) {
          func_0x01dc9300(param_1,*(byte *)(param_1 + 0x4b47a),0);
          *(undefined2 *)(param_1 + 0x4b479) = 0;
        }
      }
      else {
        *(double *)(param_1 + 0x4b458) = *(double *)(param_1 + 0x4af98);
        bVar8 = *(byte *)(param_1 + 0x4b478) ^ 1;
LAB_01f527fa:
        func_0x01dca230(param_1,bVar8,0);
        *(undefined1 *)(param_1 + 0x4b478) = 0;
      }
      lVar24 = *(long *)(param_1 + 0xd30);
    }
    if (lVar24 == -1) {
      if (((ulong)puVar22 & 1) == 0) {
        return;
      }
      cVar9 = (*(code *)PTR_DAT_0415dde0)();
      puVar30 = PTR_DAT_04160170;
      puVar22 = PTR_clock_nanosleep_0415b428;
      if (cVar9 != '\0') {
        puStack_60 = &UNK_0219d16a;
        (*(code *)PTR_DAT_0415b358)(&dStack_58,&UNK_00342d40,0x20);
        pcVar31 = pcStack_48;
        pauVar23 = uStack_50;
        if (dStack_58 != -NAN) {
          dStack_38 = dStack_58;
          puStack_60 = &UNK_0219d1de;
          (*(code *)PTR_DAT_0415a318)(&UNK_00c8fd31,0x2b,&dStack_38,&UNK_040242e8,&UNK_04024cc0);
                    /* WARNING: Does not return */
          pcVar4 = (code *)invalidInstructionException();
          (*pcVar4)();
        }
        puStack_60 = &UNK_0219d186;
        (*(code *)PTR_DAT_0415f968)(uStack_50,3000);
        (*pauVar23)[0] = 0;
        if (pcVar31 != (char *)0x0) {
          (*(code *)PTR_DAT_0415a198)(pauVar23);
          return;
        }
        return;
      }
      auVar34._8_8_ = 0;
      auVar34._0_8_ = *(ulong *)(param_1 + 0x4af88);
      auVar38._8_8_ = 0;
      auVar38._0_8_ = _DAT_00328290;
      auVar41 = vunpcklps_avx(auVar34,auVar38);
      auVar6 = vsubpd_avx(auVar41,_DAT_00326090);
      auVar41 = vshufpd_avx(auVar6,auVar6,1);
      auVar40._8_8_ = 0;
      auVar40._0_8_ = *(ulong *)(param_1 + 0x48db0);
      auVar33 = vunpcklps_avx(auVar40,auVar38);
      auVar39 = vsubpd_avx(auVar33,_DAT_00326090);
      auVar33 = vshufpd_avx(auVar39,auVar39,1);
      dStack_38 = (auVar41._0_8_ + auVar6._0_8_) / (auVar33._0_8_ + auVar39._0_8_);
      do {
        puStack_60 = &UNK_0219ce25;
        auVar41 = func_0x021827c0(dStack_38);
        pcVar31 = auVar41._0_8_;
        if (pcVar31 != (char *)0x0 || auVar41._8_4_ != 0) {
          uVar21 = auVar41._8_8_ & 0xffffffff;
code_r0x0219ce40:
          do {
            pcStack_48 = (char *)0x7fffffffffffffff;
            if (pcVar31 < (char *)0x7fffffffffffffff) {
              pcStack_48 = pcVar31;
            }
            pcVar31 = pcVar31 + -(long)pcStack_48;
            puStack_60 = &UNK_0219ce67;
            uStack_40 = uVar21;
            iVar12 = (*(code *)puVar22)(1,0,&pcStack_48,&pcStack_48);
            uStack_50 = (undefined1 (*) [16])CONCAT44(iVar12,(undefined4)uStack_50);
            if (iVar12 == 0) {
              uVar21 = 0;
            }
            else {
              if (iVar12 != 4) {
                puStack_60 = &UNK_0219ceca;
                (*(code *)PTR_DAT_0415b430)(0,(long)&uStack_50 + 4,&UNK_003332a8,0);
                pcVar4 = (code *)swi(3);
                (*pcVar4)();
                return;
              }
              pcVar31 = pcVar31 + (long)pcStack_48;
              uVar21 = uStack_40;
              if (0 < (long)uStack_40) goto code_r0x0219ce40;
            }
          } while (pcVar31 != (char *)0x0);
        }
        puStack_60 = &UNK_0219cdf6;
        (*(code *)PTR_DAT_0415f470)();
        puStack_60 = &UNK_0219ce00;
        func_0x01e799f0(param_1 + 0x4afc0);
        puStack_60 = &UNK_0219ce06;
        (*(code *)PTR_DAT_0415de48)();
        puStack_60 = &UNK_0219ce08;
        (*(code *)puVar30)();
        if ((extraout_EDX_00 & 0x1010000) != 0x10000) {
          return;
        }
      } while( true );
    }
    uStack_40 = param_1 + 0xf60;
    uStack_50 = (undefined1 (*) [16])(param_1 + 0xd98);
    uStack_130 = param_1 + 0x4afc0;
LAB_01f528d6:
    if (*(long *)(param_1 + 0xf78) != 0) {
      lVar24 = *(long *)(param_1 + 0xf70);
      lVar13 = *(long *)(param_1 + 0xf68);
      uVar21 = 0;
      if (*(ulong *)(param_1 + 0xf60) <= lVar24 + 1U) {
        uVar21 = *(ulong *)(param_1 + 0xf60);
      }
      *(ulong *)(param_1 + 0xf70) = (lVar24 - uVar21) + 1;
      *(long *)(param_1 + 0xf78) = *(long *)(param_1 + 0xf78) + -1;
      unaff_RBX = *(undefined1 (**) [16])(lVar13 + lVar24 * 0x18);
      if (unaff_RBX == (undefined1 (*) [16])0xffffffffffffffff) goto LAB_01f529f0;
      pauVar29 = *(undefined1 (**) [16])(lVar13 + 8 + lVar24 * 0x18);
      uVar21 = (ulong)unaff_RBX ^ 0x8000000000000000;
      if (-1 < (long)unaff_RBX) {
        uVar21 = 2;
      }
      if (uVar21 == 0) {
        uVar28 = *(uint *)(lVar13 + 0x10 + lVar24 * 0x18);
        unaff_R14 = (undefined1 (*) [16])(ulong)uVar28;
        pauStack_160 = pauVar29;
        func_0x01dca230(param_1,1,1,unaff_R14);
        uStack_e8 = _DAT_0033e240;
        uStack_e0 = _UNK_0033e248;
        uStack_d8 = _UNK_0033e250;
        uStack_d0 = _UNK_0033e258;
        dStack_c8 = 0.0;
        bStack_e9 = 0;
        lVar24 = 0;
        do {
          while( true ) {
            uVar21 = *(ulong *)(param_1 + 0x4a8d8 + lVar24);
            pauStack_158 = (undefined1 (*) [16])
                           CONCAT17((char)uVar21,
                                    CONCAT16((char)(uVar21 >> 8),
                                             CONCAT15((char)(uVar21 >> 0x10),
                                                      CONCAT14((char)(uVar21 >> 0x18),
                                                               CONCAT13((char)(uVar21 >> 0x20),
                                                                        CONCAT12((char)(uVar21 >>
                                                                                       0x28),
                                                                                 CONCAT11((char)(
                                                  uVar21 >> 0x30),(char)(uVar21 >> 0x38))))))));
            uVar15 = (ulong)bStack_e9;
            if (uVar15 < 0x38) break;
            (*(code *)PTR_memcpy_0415a260)((long)&pauStack_128 + uVar15,&pauStack_158,0x40 - uVar15)
            ;
            dStack_c8 = (double)((long)dStack_c8 + 1);
            if ((DAT_0416f9da == '\x01') ||
               ((DAT_0416f9da == -1 && (cVar9 = func_0x03045900(), cVar9 != '\0')))) {
              func_0x03045600(&uStack_e8,&pauStack_128,1);
            }
            else {
              func_0x03042d40(&uStack_e8,&pauStack_128,1);
            }
            uVar21 = uVar15 - 0x38;
            bStack_e9 = (byte)uVar21;
            (*(code *)PTR_memcpy_0415a260)
                      (&pauStack_128,
                       (long)&pauStack_118 + (uVar21 & 0x7fffffffffffffc0) + (0x40 - uVar15) + -0x40
                       ,uVar21);
            lVar24 = lVar24 + 8;
            if (lVar24 == 0x100) goto LAB_01f5307f;
          }
          *(ulong *)((long)&pauStack_128 + uVar15) =
               uVar21 >> 0x38 | (uVar21 & 0xff000000000000) >> 0x28 |
               (uVar21 & 0xff0000000000) >> 0x18 | (uVar21 & 0xff00000000) >> 8 |
               (uVar21 & 0xff000000) << 8 | (uVar21 & 0xff0000) << 0x18 | (uVar21 & 0xff00) << 0x28
               | uVar21 << 0x38;
          bStack_e9 = bStack_e9 + 8;
          lVar24 = lVar24 + 8;
        } while (lVar24 != 0x100);
LAB_01f5307f:
        dStack_58 = dStack_c8;
        uStack_80 = CONCAT17(bStack_e9,uStack_f0);
        uStack_78 = uStack_e8;
        uStack_70 = uStack_e0;
        uStack_68 = uStack_d8;
        puStack_60 = (undefined *)uStack_d0;
        pauStack_98 = pauStack_108;
        uStack_90 = uStack_100;
        uStack_88 = uStack_f8;
        pauStack_b8 = pauStack_128;
        pauStack_b0 = pauStack_120;
        pauStack_a8 = pauStack_118;
        pauStack_a0 = pauStack_110;
        func_0x01f5e200(&pauStack_158);
        unaff_RBX = pauStack_160;
        unaff_R15 = (undefined1 (*) [16])
                    CONCAT17((char)pauStack_158,
                             CONCAT16((char)((ulong)pauStack_158 >> 8),
                                      CONCAT15((char)((ulong)pauStack_158 >> 0x10),
                                               CONCAT14((char)((ulong)pauStack_158 >> 0x18),
                                                        CONCAT13((char)((ulong)pauStack_158 >> 0x20)
                                                                 ,CONCAT12((char)((ulong)
                                                  pauStack_158 >> 0x28),
                                                  CONCAT11((char)((ulong)pauStack_158 >> 0x30),
                                                           (char)((ulong)pauStack_158 >> 0x38)))))))
                            );
        puVar22 = (undefined *)
                  CONCAT17((char)puStack_150,
                           CONCAT16((char)((ulong)puStack_150 >> 8),
                                    CONCAT15((char)((ulong)puStack_150 >> 0x10),
                                             CONCAT14((char)((ulong)puStack_150 >> 0x18),
                                                      CONCAT13((char)((ulong)puStack_150 >> 0x20),
                                                               CONCAT12((char)((ulong)puStack_150 >>
                                                                              0x28),
                                                                        CONCAT11((char)((ulong)
                                                  puStack_150 >> 0x30),
                                                  (char)((ulong)puStack_150 >> 0x38))))))));
        pauVar29 = pauStack_160 + 1;
        LOCK();
        bVar32 = pauStack_160[1][0] == '\0';
        if (bVar32) {
          pauStack_160[1][0] = 1;
        }
        UNLOCK();
        if (!bVar32) {
          (*(code *)PTR_DAT_0415b410)(pauVar29);
        }
        if (uVar28 == 0xffffffff) {
          (*(code *)PTR_DAT_0415ab08)(&UNK_00b44f4c,0x25,&UNK_0400dec8);
          goto LAB_01f536ef;
        }
        *(uint *)(unaff_RBX[4] + 8) = uVar28;
        *(undefined4 *)unaff_RBX[4] = 1;
        *(uint *)(unaff_RBX[4] + 4) = uVar28;
        *(undefined8 *)(unaff_RBX[2] + 8) = 0;
        *(undefined8 *)unaff_RBX[2] = 1;
        *(undefined **)unaff_RBX[3] = puVar22;
        *(undefined1 (**) [16])(unaff_RBX[3] + 8) = unaff_R15;
        LOCK();
        bVar32 = unaff_RBX[1][0] == '\x01';
        if (bVar32) {
          unaff_RBX[1][0] = 0;
        }
        UNLOCK();
        if (!bVar32) {
          (*(code *)PTR_DAT_0415b418)(pauVar29);
        }
        LOCK();
        *(long *)*pauStack_160 = *(long *)*pauStack_160 + -1;
        UNLOCK();
        if (*(long *)*pauStack_160 == 0) {
          (*(code *)PTR_DAT_0415d6e8)(&pauStack_160);
        }
      }
      else {
        if (uVar21 != 1) {
          uVar21 = *(ulong *)(lVar13 + lVar24 * 0x18 + 0x10);
          iVar12 = *(int *)(param_1 + 0x1010);
          *(bool *)(param_1 + 0x1014) = *(int *)(param_1 + 0x100c) < iVar12;
          iVar11 = *(int *)(param_1 + 0x100c) + 1;
          *(int *)(param_1 + 0x100c) = iVar11;
          if (iVar11 < iVar12) {
            iVar11 = iVar12;
          }
          *(int *)(param_1 + 0x1010) = iVar11;
          uVar15 = (long)unaff_RBX * 0xc;
          if (uVar21 == 0) goto LAB_01f5337b;
          uVar19 = (ulong)((uint)uVar21 & 3);
          if (uVar21 < 4) {
            uVar25 = 0;
            goto LAB_01f53335;
          }
          puVar22 = pauVar29[2] + 8;
          uVar25 = 0;
          do {
            uVar3 = puVar22[-0x24];
            *(undefined4 *)(*pauVar29 + uVar25 * 8) = *(undefined4 *)(puVar22 + -0x28);
            (*pauVar29)[uVar25 * 8 + 4] = uVar3;
            uVar3 = puVar22[-0x18];
            *(undefined4 *)(*pauVar29 + uVar25 * 8 + 8) = *(undefined4 *)(puVar22 + -0x1c);
            (*pauVar29)[uVar25 * 8 + 0xc] = uVar3;
            uVar3 = puVar22[-0xc];
            *(undefined4 *)(pauVar29[1] + uVar25 * 8) = *(undefined4 *)(puVar22 + -0x10);
            pauVar29[1][uVar25 * 8 + 4] = uVar3;
            uVar3 = *puVar22;
            *(undefined4 *)(pauVar29[1] + uVar25 * 8 + 8) = *(undefined4 *)(puVar22 + -4);
            pauVar29[1][uVar25 * 8 + 0xc] = uVar3;
            uVar25 = uVar25 + 4;
            puVar22 = puVar22 + 0x30;
          } while ((uVar21 & 0xffffffffffffffc) != uVar25);
          if (uVar19 != 0) {
LAB_01f53335:
            puVar22 = *pauVar29 + uVar25 * 0xc + 4;
            uVar26 = 0;
            do {
              uVar3 = *puVar22;
              *(undefined4 *)(*pauVar29 + uVar26 * 8 + uVar25 * 8) = *(undefined4 *)(puVar22 + -4);
              (*pauVar29)[uVar26 * 8 + uVar25 * 8 + 4] = uVar3;
              uVar26 = uVar26 + 1;
              puVar22 = puVar22 + 0xc;
            } while (uVar19 != uVar26);
          }
LAB_01f5337b:
          if ((uVar15 & 4) == 0) {
            lVar24 = *(long *)*pauVar23;
          }
          else {
            uVar19 = uVar15 & 0xfffffffffffffff8;
            if (uVar19 == 0) {
              (*(code *)PTR_DAT_0415a198)(pauVar29);
              pauVar29 = (undefined1 (*) [16])0x4;
              lVar24 = *(long *)*pauVar23;
            }
            else {
              pauVar29 = (undefined1 (*) [16])(*(code *)PTR_DAT_0415a1f0)(pauVar29,uVar19,4);
              if (pauVar29 == (undefined1 (*) [16])0x0) {
                (*(code *)PTR_DAT_0415a270)(4,uVar19);
                goto LAB_01f536ef;
              }
              lVar24 = *(long *)*pauVar23;
            }
          }
          if (lVar24 != -1) {
            if (*(long *)(param_1 + 0xf48) != 0) {
              (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0xf50));
            }
            *(ulong *)(param_1 + 0xf48) = uVar15 >> 3;
            *(undefined1 (**) [16])(param_1 + 0xf50) = pauVar29;
            *(ulong *)(param_1 + 0xf58) = uVar21;
            return;
          }
          (*(code *)PTR_DAT_0415a200)(&UNK_0400d200);
          goto LAB_01f536ef;
        }
        unaff_R14 = pauVar29 + 1;
        LOCK();
        bVar32 = pauVar29[1][0] == '\0';
        if (bVar32) {
          pauVar29[1][0] = 1;
        }
        UNLOCK();
        pauStack_b8 = pauVar29;
        if (!bVar32) {
          (*(code *)PTR_DAT_0415b410)(unaff_R14,2,0xffffffff);
        }
        bVar8 = pauVar29[4][0];
        unaff_RBX = (undefined1 (*) [16])(ulong)bVar8;
        if (bVar8 == 0) {
          LOCK();
          bVar32 = (*unaff_R14)[0] == '\x01';
          if (bVar32) {
            (*unaff_R14)[0] = 0;
          }
          UNLOCK();
          if (!bVar32) goto LAB_01f531ed;
        }
        else {
          pauVar29 = (undefined1 (*) [16])(ulong)*(uint *)(pauVar29[4] + 4);
          LOCK();
          bVar32 = (*unaff_R14)[0] == '\x01';
          if (bVar32) {
            (*unaff_R14)[0] = 0;
          }
          UNLOCK();
          if (!bVar32) {
LAB_01f531ed:
            (*(code *)PTR_DAT_0415b418)(unaff_R14);
            if (bVar8 == 0) goto LAB_01f531b4;
          }
          func_0x01dc9300(param_1,1,1,(ulong)pauVar29 & 0xffffffff);
          if (*(long *)*pauVar23 == -1) {
            (*(code *)PTR_DAT_0415a200)(&UNK_0400ceb8);
            goto LAB_01f536ef;
          }
          *(int *)(param_1 + 0x100c) = (int)pauVar29;
        }
LAB_01f531b4:
        LOCK();
        *(long *)*pauStack_b8 = *(long *)*pauStack_b8 + -1;
        UNLOCK();
        if (*(long *)*pauStack_b8 == 0) {
          (*(code *)PTR_DAT_0415d6e8)(&pauStack_b8);
        }
      }
LAB_01f528c7:
      if (*(long *)*pauVar23 == -1) goto LAB_01f53511;
      goto LAB_01f528d6;
    }
LAB_01f529f0:
    func_0x0218f930(pauVar23);
    unaff_R15 = *(undefined1 (**) [16])(param_1 + 0xdb0);
    *(undefined8 *)(param_1 + 0xdb0) = 0;
    pauStack_b8 = uStack_50;
    pauStack_a8 = (undefined1 (*) [16])0x0;
    pauStack_a0 = (undefined1 (*) [16])0x0;
    pauStack_b0 = unaff_R15;
    if (unaff_R15 == (undefined1 (*) [16])0x0) {
LAB_01f52d0c:
      *(undefined8 *)(param_1 + 0xda8) = 0;
      lVar24 = 0;
    }
    else {
      unaff_RBX = (undefined1 (*) [16])0x0;
      do {
        puVar30 = (undefined *)0x0;
        if (*(undefined **)(param_1 + 0xd98) <= *unaff_RBX + *(long *)(param_1 + 0xda8)) {
          puVar30 = *(undefined **)(param_1 + 0xd98);
        }
        lVar24 = ((long)(*unaff_RBX + *(long *)(param_1 + 0xda8)) - (long)puVar30) * 0x40;
        bVar8 = *(byte *)(*(long *)(param_1 + 0xda0) + lVar24);
        if (6 < bVar8) break;
        unaff_RBX = (undefined1 (*) [16])(*unaff_RBX + 1);
        unaff_R15 = (undefined1 (*) [16])(unaff_R15[-1] + 0xf);
        switch(bVar8) {
        case 2:
          if (*(char *)(param_1 + 0x1018) == '\0') {
            *(undefined1 *)(param_1 + 0x1018) = 1;
            unaff_R14 = (undefined1 (*) [16])0x1a;
            bVar32 = false;
            puVar22 = &UNK_00b44033;
            goto code_r0x01f52b2d;
          }
          break;
        case 3:
          uVar18 = 0x29;
          puVar30 = &UNK_00b4404d;
          goto code_r0x01f52b96;
        case 4:
          uVar18 = 0x21;
          puVar30 = &UNK_0032ae50;
code_r0x01f52b96:
          pauStack_158 = (undefined1 (*) [16])&UNK_01126456;
          puStack_150 = (undefined *)0x6;
          cVar9 = func_0x031c4920(puVar30,uVar18);
          if (cVar9 == '\0') {
            if (iRam000000000416fa20 != 0) {
              func_0x03191a1e();
            }
            dStack_38 = 3.39001324732395e-316;
            pauStack_128 = (undefined1 (*) [16])&dStack_38;
            pauVar29 = (undefined1 (*) [16])
                       (*(code *)PTR_DAT_0415f960)(&pauStack_128,puVar30,uVar18);
            if (pauVar29 != (undefined1 (*) [16])0x0) {
              pauStack_128 = (undefined1 (*) [16])&pauStack_158;
              pauStack_120 = (undefined1 (*) [16])&UNK_031d0d70;
              pauStack_118 = (undefined1 (*) [16])&pauStack_160;
              pauStack_110 = (undefined1 (*) [16])PTR_DAT_0415b558;
              pauStack_160 = pauVar29;
              pauStack_a8 = unaff_RBX;
              pauStack_98 = unaff_R15;
              (*(code *)PTR_DAT_0415a6f0)(&UNK_00395d8d,&pauStack_128,&UNK_040e7990);
              goto LAB_01f536ef;
            }
          }
          break;
        case 5:
          pauStack_158 = (undefined1 (*) [16])
                         CONCAT44(pauStack_158._4_4_,
                                  *(undefined4 *)(*(long *)(param_1 + 0xda0) + lVar24 + 4));
          pauStack_128 = (undefined1 (*) [16])&pauStack_158;
          pauStack_120 = (undefined1 (*) [16])PTR_DAT_0415abe8;
          (*(code *)PTR_DAT_0415f3a8)(&UNK_003b6215,&pauStack_128);
          break;
        case 6:
          (*(code *)PTR_DAT_0415deb8)(&UNK_0032a840,0x21);
          unaff_R14 = (undefined1 (*) [16])0xf;
          bVar32 = true;
          puVar22 = &UNK_00b44061;
code_r0x01f52b2d:
          pcStack_48 = *unaff_R14 + 1;
          unaff_R12 = (undefined1 (*) [16])(*(code *)PTR_DAT_0415a1f8)(pcStack_48,1);
          if (unaff_R12 == (undefined1 (*) [16])0x0) goto code_r0x01f536bc;
          (*(code *)PTR_memcpy_0415a260)(unaff_R12,puVar22,unaff_R14);
          if (!bVar32) {
            pauVar29 = (undefined1 (*) [16])
                       (((ulong)(puVar22 + 7) & 0xfffffffffffffff8) - (long)puVar22);
            if (pauVar29 == (undefined1 (*) [16])0x0) {
              pauVar17 = (undefined1 (*) [16])0x0;
            }
            else {
              pauVar14 = (undefined1 (*) [16])0x0;
              do {
                pauVar17 = pauVar14;
                pauVar14 = unaff_RBX;
                pauVar7 = unaff_R15;
                if ((*pauVar17)[(long)puVar22] == '\0') goto LAB_01f53657;
                puVar30 = *pauVar17;
                pauVar17 = pauVar29;
                pauVar14 = (undefined1 (*) [16])(puVar30 + 1);
              } while (pauVar29 != (undefined1 (*) [16])(puVar30 + 1));
            }
            do {
              auVar37._8_8_ = _DAT_003f2008;
              auVar37._0_8_ = _DAT_003f2008;
              auVar41 = vpsubq_avx(auVar37,*(undefined1 (*) [16])(*pauVar17 + (long)puVar22));
              auVar41 = vpor_avx(auVar41,*(undefined1 (*) [16])(*pauVar17 + (long)puVar22));
              if ((auVar41._8_8_ & auVar41._0_8_ & 0x8080808080808080) != 0x8080808080808080) break;
              pauVar17 = pauVar17 + 1;
            } while (pauVar17 <= unaff_R14 + -1);
            do {
              if (unaff_R14 == pauVar17) goto code_r0x01f52ca4;
              pauVar14 = unaff_RBX;
              pauVar7 = unaff_R15;
              if ((*pauVar17)[(long)puVar22] == '\0') goto LAB_01f53657;
              pauVar17 = (undefined1 (*) [16])(*pauVar17 + 1);
            } while( true );
          }
          pauVar17 = (undefined1 (*) [16])0x0;
          do {
            pauVar14 = unaff_RBX;
            pauVar7 = unaff_R15;
            if ((*pauVar17)[(long)puVar22] == '\0') goto LAB_01f53657;
            pauVar17 = (undefined1 (*) [16])(*pauVar17 + 1);
          } while (unaff_R14 != pauVar17);
code_r0x01f52ca4:
          pauStack_128 = (undefined1 (*) [16])(*unaff_R14 + 1);
          pauStack_120 = unaff_R12;
          pauStack_118 = unaff_R14;
          auVar41 = (*(code *)PTR_DAT_0415b320)(&pauStack_128);
          puVar16 = auVar41._0_8_;
          (*(code *)PTR_DAT_0415f968)(puVar16,6000);
          *puVar16 = 0;
          if (auVar41._8_8_ != 0) {
            (*(code *)PTR_DAT_0415a198)(puVar16);
          }
        }
      } while (unaff_R15 != (undefined1 (*) [16])0x0);
      lVar24 = *(long *)(param_1 + 0xdb0);
      if (lVar24 == 0) goto LAB_01f52d0c;
    }
    *(long *)(param_1 + 0xdb0) = lVar24;
    func_0x01f49060(pauVar23);
    if (*(long *)(param_1 + 0xd30) == -1) {
      (*(code *)PTR_DAT_0415a200)(&UNK_0400ce10);
    }
    else {
      uVar10 = func_0x01e799f0(uStack_130,0);
      unaff_R14 = (undefined1 (*) [16])(ulong)extraout_EDX;
      pauStack_b8 = *(undefined1 (**) [16])(param_1 + 0xdd0);
      pauStack_a8 = (undefined1 (*) [16])(*pauStack_b8 + *(long *)(param_1 + 0xdd8) + 1);
      auVar41 = *pauStack_b8;
      pauStack_a0 = (undefined1 (*) [16])
                    CONCAT62(pauStack_a0._2_6_,
                             ~((ushort)(SUB161(auVar41 >> 7,0) & 1) |
                               (ushort)(SUB161(auVar41 >> 0xf,0) & 1) << 1 |
                               (ushort)(SUB161(auVar41 >> 0x17,0) & 1) << 2 |
                               (ushort)(SUB161(auVar41 >> 0x1f,0) & 1) << 3 |
                               (ushort)(SUB161(auVar41 >> 0x27,0) & 1) << 4 |
                               (ushort)(SUB161(auVar41 >> 0x2f,0) & 1) << 5 |
                               (ushort)(SUB161(auVar41 >> 0x37,0) & 1) << 6 |
                               (ushort)(SUB161(auVar41 >> 0x3f,0) & 1) << 7 |
                               (ushort)(SUB161(auVar41 >> 0x47,0) & 1) << 8 |
                               (ushort)(SUB161(auVar41 >> 0x4f,0) & 1) << 9 |
                               (ushort)(SUB161(auVar41 >> 0x57,0) & 1) << 10 |
                               (ushort)(SUB161(auVar41 >> 0x5f,0) & 1) << 0xb |
                               (ushort)(SUB161(auVar41 >> 0x67,0) & 1) << 0xc |
                               (ushort)(SUB161(auVar41 >> 0x6f,0) & 1) << 0xd |
                               (ushort)(SUB161(auVar41 >> 0x77,0) & 1) << 0xe |
                              (ushort)(byte)(auVar41[0xf] >> 7) << 0xf));
      pauStack_b0 = pauStack_b8 + 1;
      pauStack_98 = *(undefined1 (**) [16])(param_1 + 0xde8);
      func_0x022e9430(&pauStack_128,&pauStack_b8);
      if (pauStack_118 != (undefined1 (*) [16])0x0) {
        uVar18 = *(undefined8 *)*pauStack_120;
        if (pauStack_128 != (undefined1 (*) [16])0x0) {
          (*(code *)PTR_DAT_0415a198)();
        }
        func_0x0218ea20(&pauStack_128,pauVar23,uVar18,uVar10,extraout_EDX & 1);
        if (pauStack_128 != (undefined1 (*) [16])0xffffffffffffffff) {
          pauStack_b8 = pauStack_128;
          pauStack_b0 = pauStack_120;
          pauStack_a8 = pauStack_118;
          pauStack_a0 = pauStack_110;
          (*(code *)PTR_DAT_0415a318)(&UNK_00b43f6f,0x2b,&pauStack_b8,&UNK_0400b978,&UNK_0400ce40);
          goto LAB_01f536ef;
        }
        if (*(char *)(param_1 + 0x1018) == '\0') {
          func_0x0218f930(pauVar23);
          func_0x02191280(&pauStack_128,pauVar23);
          unaff_RBX = pauVar23;
          if (pauStack_128 == (undefined1 (*) [16])0xffffffffffffffff) {
            pauStack_a0 = (undefined1 (*) [16])((long)pauStack_118 + (long)pauStack_110 * 0x18);
            pauStack_b8 = pauStack_118;
            pauStack_a8 = pauStack_120;
            pauStack_b0 = pauStack_118;
            func_0x01fd9840(uStack_40);
            goto LAB_01f528c7;
          }
          if (pauStack_128 != (undefined1 (*) [16])0x8000000000000000) {
            pauStack_b8 = pauStack_128;
            pauStack_b0 = pauStack_120;
            pauStack_a8 = pauStack_118;
            pauStack_a0 = pauStack_110;
            pauStack_158 = (undefined1 (*) [16])&pauStack_b8;
            puStack_150 = PTR_DAT_0415d098;
            (*(code *)PTR_DAT_0415a6f0)(&UNK_0037f354,&pauStack_158,&UNK_0400ce58);
            goto LAB_01f536ef;
          }
          (*(code *)PTR_DAT_0415f3a8)(&UNK_00b44070);
        }
        else {
          pauVar29 = (undefined1 (*) [16])(*(code *)PTR_DAT_0415a1f8)(0x30);
          if (pauVar29 == (undefined1 (*) [16])0x0) goto LAB_01f5370a;
          *(undefined4 *)*pauVar29 = 0;
          (*pauVar29)[4] = 0;
          (*pauVar29)[8] = 2;
          *(undefined4 *)(*pauVar29 + 0xc) = 0;
          pauVar29[1][0] = 0;
          pauVar29[1][4] = 2;
          *(undefined4 *)(pauVar29[1] + 8) = 0;
          pauVar29[1][0xc] = 0;
          pauVar29[2][0] = 2;
          *(undefined4 *)(pauVar29[2] + 4) = 0;
          pauVar29[2][8] = 0;
          pauVar29[2][0xc] = 2;
          pauStack_b8 = (undefined1 (*) [16])0x4;
          pauStack_a8 = (undefined1 (*) [16])0x4;
          uVar21 = *(ulong *)(param_1 + 0xf60);
          uVar15 = *(ulong *)(param_1 + 0xf78);
          pauStack_b0 = pauVar29;
          if (uVar15 == uVar21) {
            (*(code *)PTR_DAT_0415f970)(uStack_40);
            uVar21 = *(ulong *)(param_1 + 0xf60);
            uVar15 = *(ulong *)(param_1 + 0xf78);
          }
          *(ulong *)(param_1 + 0xf78) = uVar15 + 1;
          uVar15 = uVar15 + *(long *)(param_1 + 0xf70);
          uVar19 = 0;
          if (uVar21 <= uVar15) {
            uVar19 = uVar21;
          }
          lVar13 = uVar15 - uVar19;
          lVar24 = *(long *)(param_1 + 0xf68);
          *(undefined1 (**) [16])(lVar24 + 0x10 + lVar13 * 0x18) = pauStack_a8;
          puVar2 = (undefined8 *)(lVar24 + lVar13 * 0x18);
          *puVar2 = pauStack_b8;
          puVar2[1] = pauStack_b0;
        }
        goto LAB_01f528c7;
      }
    }
    (*(code *)PTR_DAT_0415a200)(&UNK_0400ce28);
    goto LAB_01f536ef;
  }
  pauVar14 = *(undefined1 (**) [16])(param_1 + 0x4b430);
  bVar32 = (long)pauVar29 < (long)pauVar14;
  if (pauVar29 == pauVar14) {
    bVar32 = uVar27 < uVar28;
  }
  uStack_50 = (undefined1 (*) [16])CONCAT71(uStack_50._1_7_,(char)puVar22);
  if (bVar32) {
    puStack_150 = (undefined *)CONCAT44(puStack_150._4_4_,uVar28);
    pauStack_120 = (undefined1 (*) [16])CONCAT44(pauStack_120._4_4_,uVar27);
    pauStack_158 = pauVar14;
    uStack_130 = uVar21;
    pauStack_128 = pauVar29;
    func_0x031a95b0(&pauStack_b8,&pauStack_158,&pauStack_128);
    pauVar29 = (undefined1 (*) [16])((ulong)pauStack_a8 & 0xffffffff);
    uVar28 = (uint)pauStack_a8;
    pauVar17 = pauStack_b0;
    if ((char)pauStack_b8 != '\0') {
      uVar28 = 0;
      pauVar17 = (undefined1 (*) [16])0x0;
      pauVar29 = (undefined1 (*) [16])0x0;
    }
    (*(code *)PTR_DAT_0415f958)(pauVar17,pauVar29);
    bVar32 = pauVar17 < *(undefined1 (**) [16])(param_1 + 0x4b420);
    if (pauVar17 == *(undefined1 (**) [16])(param_1 + 0x4b420)) {
      bVar32 = uVar28 < *(uint *)(param_1 + 0x4b428);
    }
    uVar21 = uStack_130;
    if (bVar32) {
      *(undefined1 (**) [16])(param_1 + 0x4b420) = pauVar17;
      goto LAB_01f524b4;
    }
  }
  else {
    *(undefined8 *)(param_1 + 0x4b420) = 0;
    uVar28 = 0;
LAB_01f524b4:
    *(uint *)(param_1 + 0x4b428) = uVar28;
  }
  iVar11 = (int)uVar21;
  unaff_RBX = (undefined1 (*) [16])(*unaff_R15 + (long)*pauVar14);
  puVar22 = (undefined *)((ulong)uStack_50 & 0xff);
  if ((long)unaff_R15 < 0 == SCARRY8((long)pauVar14,(long)unaff_R15)) {
    uVar28 = iVar11 + iVar12;
    if (999999999 < uVar28) {
      bVar32 = SCARRY8((long)unaff_RBX,1);
      unaff_RBX = (undefined1 (*) [16])(*unaff_RBX + 1);
      if (bVar32) goto LAB_01f536a3;
      uVar28 = uVar28 + 0xc4653600;
    }
    unaff_R12 = (undefined1 (*) [16])(ulong)uVar28;
    auVar42 = func_0x031a9670(1);
    pauVar17 = auVar42._0_8_;
    pauVar29 = unaff_RBX;
LAB_01f52510:
    if (pauVar29 == pauVar17) {
      pauVar14 = pauVar17;
      if (auVar42._8_4_ < (uint)unaff_R12) goto LAB_01f5255f;
    }
    else {
      pauVar14 = pauVar29;
      if ((long)pauVar17 < (long)pauVar29) goto LAB_01f5255f;
    }
    bVar32 = SCARRY8((long)pauVar29,(long)unaff_R15);
    pauVar29 = (undefined1 (*) [16])(*unaff_R15 + (long)*pauVar29);
    if (bVar32 != (long)unaff_R15 < 0) goto LAB_01f53607;
    uVar28 = (uint)unaff_R12 + iVar12;
    unaff_R12 = (undefined1 (*) [16])(ulong)uVar28;
    if (999999999 < uVar28) {
      bVar32 = SCARRY8((long)pauVar29,1);
      pauVar29 = (undefined1 (*) [16])(*pauVar29 + 1);
      if (bVar32) goto LAB_01f53607;
      unaff_R12 = (undefined1 (*) [16])(ulong)(uVar28 + 0xc4653600);
    }
    goto LAB_01f52510;
  }
LAB_01f536a3:
  (*(code *)PTR_DAT_0415a990)(&UNK_01126d6e,0x28,&UNK_0400d1d0);
code_r0x01f536bc:
  pauStack_a8 = unaff_RBX;
  pauStack_98 = unaff_R15;
  (*(code *)PTR_DAT_0415a1e8)(1,pcStack_48);
LAB_01f536ef:
                    /* WARNING: Does not return */
  pcVar4 = (code *)invalidInstructionException();
  (*pcVar4)();
LAB_01f53511:
  uVar28 = (*(code *)PTR_DAT_0415a200)(&UNK_0400cea0);
LAB_01f5351e:
  iVar12 = 2;
  if ((int)-uVar28 < 2) {
    iVar12 = -uVar28;
  }
  dVar5 = (double)iVar12 * _DAT_003f2d70;
  goto LAB_01f52311;
}

