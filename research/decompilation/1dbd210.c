
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x01ec1516) overlaps instruction at (ram,0x01ec1515)
    */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong FUN_01ebd210(undefined *param_1)

{
  char *pcVar1;
  char cVar2;
  undefined4 uVar3;
  double dVar4;
  double dVar5;
  undefined1 auVar6 [16];
  ulong uVar7;
  undefined *puVar8;
  undefined8 uVar9;
  code *pcVar10;
  ulong uVar11;
  byte *pbVar12;
  byte *pbVar13;
  byte *pbVar14;
  byte *pbVar15;
  byte *pbVar16;
  byte *pbVar17;
  byte *pbVar18;
  byte *pbVar19;
  ulong uVar20;
  uint uVar21;
  undefined *puVar22;
  undefined *extraout_RDX;
  long lVar23;
  undefined *extraout_RDX_00;
  undefined *puVar24;
  undefined *puVar25;
  int iVar26;
  undefined *unaff_RBP;
  byte *pbVar27;
  undefined *puVar28;
  byte *pbVar29;
  long lVar30;
  undefined *puVar31;
  long lVar32;
  ulong uVar33;
  undefined *in_R8;
  ulong uVar34;
  ulong in_R9;
  ulong uVar35;
  ulong in_R10;
  byte *pbVar36;
  undefined *in_R11;
  byte *pbVar37;
  undefined *puVar38;
  byte *pbVar39;
  byte *pbVar40;
  byte *pbVar41;
  undefined *puVar42;
  byte *pbVar43;
  byte *pbVar44;
  bool bVar45;
  double dVar46;
  undefined1 auVar47 [16];
  uint uStack_40;
  undefined4 uStack_3c;
  byte bStack_38;
  char cStack_37;
  uint uStack_34;
  
  uVar11 = 0;
  param_1[0x4af28] = 1;
  puVar38 = &UNK_006851e0;
LAB_01ebd268:
  *(undefined8 *)(param_1 + 0x48b80) = 0;
  puVar42 = *(undefined **)(param_1 + 0x48d90);
  if (((uint)puVar42 & 0xc0000000) != 0x80000000) {
    if ((int)((ulong)puVar42 >> 0x20) == -0x70000000) {
      puVar42 = (undefined *)((ulong)puVar42 | 0xa0000000);
      goto LAB_01ebd2a3;
    }
    func_0x0205ff30(&uStack_40,param_1,puVar42,1);
    uVar20 = CONCAT44(uStack_3c,uStack_40);
    uVar7 = (ulong)bStack_38;
    *(ulong *)(param_1 + 0x48d98) = uVar20;
    if (cStack_37 == '\0') goto LAB_01ebd2bf;
    goto LAB_01ebd25b;
  }
LAB_01ebd2a3:
  uVar20 = (ulong)((uint)puVar42 & 0x1fffffff);
  uVar7 = (ulong)puVar42 >> 0x1d ^ 1;
  *(ulong *)(param_1 + 0x48d98) = uVar20;
LAB_01ebd2bf:
  puVar31 = param_1;
  if ((uVar7 & 1) != 0) {
    puVar42 = (undefined *)(ulong)((uint)((ulong)puVar42 >> 5) & 0x1ff);
    puVar22 = param_1 + 0xb720;
    unaff_RBP = puVar22 + (long)puVar42 * 0x68;
    if ((param_1[(long)puVar42 * 0x68 + 0xb786] == '\0') ||
       (uVar21 = (uint)uVar20 & 0xfffff000, puVar22 = (undefined *)(ulong)uVar21,
       (*(uint *)(unaff_RBP + 0x60) & 0x1ffffffc) != uVar21)) {
      FUN_01e821c0(param_1,puVar42,uVar20);
    }
    uVar20 = (ulong)((uint)uVar20 >> 2 & 7);
    puVar28 = (undefined *)(ulong)*(uint *)(unaff_RBP + uVar20 * 4 + 0x40);
    (**(code **)(unaff_RBP + uVar20 * 8))();
    puVar8 = &UNK_006851e0 + *(int *)(&UNK_006851e0 + (ulong)(byte)param_1[0x48d88] * 4);
    puVar24 = extraout_RDX;
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
                    /* WARNING: Could not find normalized switch variable to match jumptable */
    switch(param_1[0x48d88]) {
    case 0:
      goto code_r0x01ebd41d;
    case 1:
code_r0x01ebd480:
      *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 4;
      param_1[0x48d88] = 3;
      break;
    case 2:
code_r0x01ebd43e:
      *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 4;
      param_1[0x48d88] = 4;
      break;
    case 3:
code_r0x01ebd452:
      *(undefined8 *)(param_1 + 0x48d90) = *(undefined8 *)(param_1 + 0x48d80);
      param_1[0x48d88] = 0;
      break;
    case 4:
code_r0x01ebd42a:
      *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 4;
      param_1[0x48d88] = 0;
      break;
    case 5:
code_r0x01ebd494:
      *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 8;
    case 6:
code_r0x01ebd49c:
      param_1[0x48d88] = 0;
      break;
    case 7:
code_r0x01ebd46c:
      *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 4;
      param_1[0x48d88] = 8;
      break;
    case 8:
code_r0x01ebd4a5:
      *(ulong *)(param_1 + 0x4a940) = (ulong)(byte)param_1[0x4a941] << 8 | 0x10;
      *(undefined8 *)(param_1 + 0x4a918) = *(undefined8 *)(param_1 + 0x48d80);
      uVar20 = *(ulong *)(param_1 + 0x4a938);
      if ((uVar20 & 2) == 0) {
        *(undefined8 *)(param_1 + 0x4a948) = *(undefined8 *)(param_1 + 0x48d80);
      }
      *(ulong *)(param_1 + 0x4a938) = uVar20 | 2;
      uVar9 = 0xffffffffbfc00380;
      if ((uVar20 & 0x400000) == 0) {
        uVar9 = 0xffffffff80000180;
      }
      *(undefined8 *)(param_1 + 0x48d90) = uVar9;
      param_1[0x48d88] = 6;
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
      break;
    case 9:
code_r0x01ec117e:
      unaff_RBP[-0x1a] = unaff_RBP[-0x1a] << 1;
                    /* WARNING: Could not recover jumptable at 0x01ec11a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar11 = (*(code *)(&UNK_00685204 + *(int *)(&UNK_00685204 + (ulong)UNK_00685b10 * 4)))();
      return uVar11;
    case 10:
      goto code_r0x01ec1255;
    case 0xb:
code_r0x01ec123e:
      puVar38 = (undefined *)0x0;
      goto code_r0x01ec1240;
    case 0xc:
code_r0x01ec124b:
      unaff_RBP[-0xe] = unaff_RBP[-0xe] << 1;
      goto code_r0x01ec124e;
    case 0xd:
code_r0x01ec1460:
      bVar45 = (uint)param_1 < (uint)puVar24;
      goto code_r0x01ec1462;
    case 0xe:
      goto code_r0x01ec1515;
    case 0xf:
code_r0x01ec1497:
      uVar21 = (uint)puVar42;
      if (puVar8 == (undefined *)0x0) goto code_r0x01ec1f8b;
      lVar23 = *(long *)(uVar20 + 0x4b380);
      uVar11 = *(ulong *)(uVar20 + 0x4b388);
      if (uVar21 < 8) {
        uVar7 = 0;
        puVar38 = unaff_RBP;
        goto code_r0x01ec1e1a;
      }
      uStack_34 = uVar21;
      if (uVar21 < 0x20) {
        uVar33 = 0;
        goto code_r0x01ec1cea;
      }
      uVar7 = (ulong)(uStack_40 & 0xffffffe0);
      puVar38 = unaff_RBP + uVar7;
      uVar33 = 0;
      do {
        pbVar40 = (byte *)(lVar23 + uVar33);
        if (uVar11 <= uVar33) {
          pbVar40 = &UNK_003698f0;
        }
        pbVar44 = (byte *)(lVar23 + 1 + uVar33);
        if (uVar11 <= uVar33 + 1) {
          pbVar44 = &UNK_003698f0;
        }
        pbVar41 = (byte *)(lVar23 + 2 + uVar33);
        if (uVar11 <= uVar33 + 2) {
          pbVar41 = &UNK_003698f0;
        }
        pbVar12 = (byte *)(lVar23 + 3 + uVar33);
        if (uVar11 <= uVar33 + 3) {
          pbVar12 = &UNK_003698f0;
        }
        pbVar13 = (byte *)(lVar23 + 4 + uVar33);
        if (uVar11 <= uVar33 + 4) {
          pbVar13 = &UNK_003698f0;
        }
        pbVar14 = (byte *)(lVar23 + 5 + uVar33);
        if (uVar11 <= uVar33 + 5) {
          pbVar14 = &UNK_003698f0;
        }
        pbVar15 = (byte *)(lVar23 + 6 + uVar33);
        if (uVar11 <= uVar33 + 6) {
          pbVar15 = &UNK_003698f0;
        }
        pbVar16 = (byte *)(lVar23 + 7 + uVar33);
        if (uVar11 <= uVar33 + 7) {
          pbVar16 = &UNK_003698f0;
        }
        pbVar17 = (byte *)(lVar23 + 8 + uVar33);
        if (uVar11 <= uVar33 + 8) {
          pbVar17 = &UNK_003698f0;
        }
        pbVar18 = (byte *)(lVar23 + 9 + uVar33);
        if (uVar11 <= uVar33 + 9) {
          pbVar18 = &UNK_003698f0;
        }
        pbVar36 = (byte *)(lVar23 + 10 + uVar33);
        if (uVar11 <= uVar33 + 10) {
          pbVar36 = &UNK_003698f0;
        }
        pbVar19 = (byte *)(lVar23 + 0xb + uVar33);
        if (uVar11 <= uVar33 + 0xb) {
          pbVar19 = &UNK_003698f0;
        }
        pbVar29 = (byte *)(lVar23 + 0xc + uVar33);
        if (uVar11 <= uVar33 + 0xc) {
          pbVar29 = &UNK_003698f0;
        }
        pbVar43 = (byte *)(lVar23 + 0xd + uVar33);
        if (uVar11 <= uVar33 + 0xd) {
          pbVar43 = &UNK_003698f0;
        }
        pbVar27 = (byte *)(lVar23 + 0xe + uVar33);
        if (uVar11 <= uVar33 + 0xe) {
          pbVar27 = &UNK_003698f0;
        }
        pbVar39 = (byte *)(lVar23 + 0xf + uVar33);
        if (uVar11 <= uVar33 + 0xf) {
          pbVar39 = &UNK_003698f0;
        }
        pbVar37 = (byte *)(lVar23 + 0x10 + uVar33);
        if (uVar11 <= uVar33 + 0x10) {
          pbVar37 = &UNK_003698f0;
        }
        auVar47 = vpinsrb_avx(ZEXT116(*pbVar40),(uint)*pbVar44,1);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar41,2);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar12,3);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar13,4);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar14,5);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar15,6);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar16,7);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar17,8);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar18,9);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar36,10);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar19,0xb);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar29,0xc);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar43,0xd);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar27,0xe);
        auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar39,0xf);
        pbVar40 = (byte *)(lVar23 + 0x11 + uVar33);
        if (uVar11 <= uVar33 + 0x11) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(ZEXT116(*pbVar37),(uint)*pbVar40,1);
        pbVar40 = (byte *)(lVar23 + 0x12 + uVar33);
        if (uVar11 <= uVar33 + 0x12) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,2);
        pbVar40 = (byte *)(lVar23 + 0x13 + uVar33);
        if (uVar11 <= uVar33 + 0x13) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,3);
        pbVar40 = (byte *)(lVar23 + 0x14 + uVar33);
        if (uVar11 <= uVar33 + 0x14) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,4);
        pbVar40 = (byte *)(lVar23 + 0x15 + uVar33);
        if (uVar11 <= uVar33 + 0x15) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,5);
        pbVar40 = (byte *)(lVar23 + 0x16 + uVar33);
        if (uVar11 <= uVar33 + 0x16) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,6);
        pbVar40 = (byte *)(lVar23 + 0x17 + uVar33);
        if (uVar11 <= uVar33 + 0x17) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,7);
        pbVar40 = (byte *)(lVar23 + 0x18 + uVar33);
        if (uVar11 <= uVar33 + 0x18) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,8);
        pbVar40 = (byte *)(lVar23 + 0x19 + uVar33);
        if (uVar11 <= uVar33 + 0x19) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,9);
        pbVar40 = (byte *)(lVar23 + 0x1a + uVar33);
        if (uVar11 <= uVar33 + 0x1a) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,10);
        pbVar40 = (byte *)(lVar23 + 0x1b + uVar33);
        if (uVar11 <= uVar33 + 0x1b) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,0xb);
        pbVar40 = (byte *)(lVar23 + 0x1c + uVar33);
        if (uVar11 <= uVar33 + 0x1c) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,0xc);
        pbVar40 = (byte *)(lVar23 + 0x1d + uVar33);
        if (uVar11 <= uVar33 + 0x1d) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,0xd);
        pbVar40 = (byte *)(lVar23 + 0x1e + uVar33);
        if (uVar11 <= uVar33 + 0x1e) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,0xe);
        pbVar40 = (byte *)(lVar23 + 0x1f + uVar33);
        if (uVar11 <= uVar33 + 0x1f) {
          pbVar40 = &UNK_003698f0;
        }
        auVar6 = vpinsrb_avx(auVar6,(uint)*pbVar40,0xf);
        *(undefined1 (*) [16])(unaff_RBP + uVar33 + 0x10) = auVar6;
        *(undefined1 (*) [16])(unaff_RBP + uVar33) = auVar47;
        uVar33 = uVar33 + 0x20;
      } while (uVar7 != uVar33);
      if ((uStack_40 & 0xffffffe0) != uStack_40) {
        uVar33 = uVar7;
        if ((uStack_40 & 0x18) != 0) {
code_r0x01ec1cea:
          uVar7 = (ulong)(uStack_40 & 0xfffffff8);
          puVar38 = unaff_RBP + uVar7;
          lVar30 = 0;
          lVar32 = lVar23;
          puVar42 = unaff_RBP;
          uVar35 = uVar7;
          do {
            pbVar40 = (byte *)(lVar32 + uVar33);
            if (uVar11 <= uVar33 + lVar30) {
              pbVar40 = &UNK_003698f0;
            }
            pbVar44 = (byte *)(lVar32 + 1 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 1) {
              pbVar44 = &UNK_003698f0;
            }
            pbVar41 = (byte *)(lVar32 + 2 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 2) {
              pbVar41 = &UNK_003698f0;
            }
            auVar47 = vpinsrb_avx(ZEXT116(*pbVar40),(uint)*pbVar44,1);
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar41,2);
            pbVar40 = (byte *)(lVar32 + 3 + uVar33);
            if (uVar11 <= uVar33 + 3 + lVar30) {
              pbVar40 = &UNK_003698f0;
            }
            pbVar44 = (byte *)(lVar32 + 4 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 4) {
              pbVar44 = &UNK_003698f0;
            }
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar40,3);
            pbVar40 = (byte *)(lVar32 + 5 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 5) {
              pbVar40 = &UNK_003698f0;
            }
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar44,4);
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar40,5);
            pbVar40 = (byte *)(lVar32 + 6 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 6) {
              pbVar40 = &UNK_003698f0;
            }
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar40,6);
            pbVar40 = (byte *)(lVar32 + 7 + uVar33);
            if (uVar11 <= uVar33 + lVar30 + 7) {
              pbVar40 = &UNK_003698f0;
            }
            auVar47 = vpinsrb_avx(auVar47,(uint)*pbVar40,7);
            *(long *)(puVar42 + uVar33) = auVar47._0_8_;
            lVar32 = lVar32 + 8;
            lVar30 = lVar30 + 8;
            uVar35 = uVar35 - 8;
            puVar42 = puVar42 + 8;
          } while (uVar33 != uVar35);
          if ((uStack_40 & 0xfffffff8) == uStack_40) goto code_r0x01ec1e4c;
        }
code_r0x01ec1e1a:
        do {
          puVar42 = (undefined *)(lVar23 + uVar7);
          if (uVar11 <= uVar7) {
            puVar42 = &UNK_003698f0;
          }
          *puVar38 = *puVar42;
          puVar38 = puVar38 + 1;
          uVar7 = uVar7 + 1;
        } while (puVar38 != unaff_RBP + CONCAT44(uStack_3c,uStack_40));
      }
      goto code_r0x01ec1e4c;
    case 0x10:
code_r0x01ec14f9:
      func_0x11bc9e47();
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
code_r0x01ebd520:
    uVar7 = *(long *)(param_1 + 0x4a920) + 1;
    *(ulong *)(param_1 + 0x4a920) = uVar7;
    if (*(ulong *)(param_1 + 0x48db8) < uVar7) {
      uVar20 = *(ulong *)(param_1 + 0x48dc0);
      if (0xf < uVar20) {
        uVar7 = (*(code *)PTR_DAT_0415a238)(uVar20,0x10,&UNK_04005f18);
LAB_01ebd5a1:
        (*(code *)PTR_DAT_0415a238)(uVar7,0x2000,&UNK_04005eb8);
        pcVar10 = (code *)swi(3);
        uVar11 = (*pcVar10)();
        return uVar11;
      }
      param_1[uVar20 * 0x10 + 0x499e0] = 0;
      pcVar10 = (code *)&UNK_01ec0130;
      if (uVar20 - 1 < 0xf) {
        pcVar10 = *(code **)(&UNK_04007cc8 + uVar20 * 8);
      }
      param_1[0x4af20] = 1;
      (*pcVar10)(param_1);
      param_1[0x4af20] = 0;
      uVar7 = func_0x01ec0150(param_1);
    }
LAB_01ebd25b:
    if (param_1[0x4af28] == '\0') {
      return uVar7;
    }
    goto LAB_01ebd268;
  }
  uVar7 = uVar20 >> 0x10;
  if (0x1fffffff < uVar20) goto LAB_01ebd5a1;
  uVar21 = (**(code **)(param_1 + uVar7 * 8 + 0x28720))(param_1,uVar20,4);
  puVar22 = (undefined *)(ulong)(uVar21 >> 0x1a);
  lVar23 = 0x48780;
  switch(puVar22) {
  case (undefined *)0x0:
    puVar22 = (undefined *)(ulong)(uVar21 & 0x3f);
    lVar23 = 0x48980;
    break;
  case (undefined *)0x1:
    puVar22 = (undefined *)(ulong)(uVar21 >> 0x10 & 0x1f);
    lVar23 = 0x48c80;
    break;
  case (undefined *)0x10:
    puVar22 = (undefined *)(ulong)(uVar21 >> 0x15 & 0x1f);
    lVar23 = 0x4aad8;
    break;
  case (undefined *)0x11:
    puVar22 = (undefined *)(ulong)(uVar21 >> 0x15 & 0x1f);
    lVar23 = 0x48dc8;
    break;
  case (undefined *)0x12:
    puVar22 = (undefined *)(ulong)(uVar21 >> 0x15 & 0x1f);
    lVar23 = 0x498d0;
  }
  puVar28 = (undefined *)(ulong)uVar21;
  (**(code **)(param_1 + (long)puVar22 * 8 + lVar23))();
  puVar8 = &UNK_006851e0 + *(int *)(&UNK_006851e0 + (ulong)(byte)param_1[0x48d88] * 4);
  puVar24 = extraout_RDX_00;
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(param_1[0x48d88]) {
  case 0:
code_r0x01ebd41d:
    *(long *)(param_1 + 0x48d90) = *(long *)(param_1 + 0x48d90) + 4;
    goto code_r0x01ebd520;
  case 1:
    goto code_r0x01ebd480;
  case 2:
    goto code_r0x01ebd43e;
  case 3:
    goto code_r0x01ebd452;
  case 4:
    goto code_r0x01ebd42a;
  case 5:
    goto code_r0x01ebd494;
  case 6:
    goto code_r0x01ebd49c;
  case 7:
    goto code_r0x01ebd46c;
  case 8:
    goto code_r0x01ebd4a5;
  case 9:
    goto code_r0x01ec117e;
  case 10:
    goto code_r0x01ec1255;
  case 0xb:
    goto code_r0x01ec123e;
  case 0xc:
    goto code_r0x01ec124b;
  case 0xd:
    goto code_r0x01ec1460;
  case 0xe:
code_r0x01ec1515:
    while( true ) {
      uVar21 = (uint)puVar42;
      pcVar1 = puVar22 + -1;
      *pcVar1 = *pcVar1 + -1;
      cVar2 = *pcVar1;
      pbVar40 = puVar8 + -1;
      *pbVar40 = *pbVar40 >> 1 | *pbVar40 << 7;
      if (cVar2 == '\0') break;
      puVar38 = in_R8;
      if (in_R8 == puVar31) {
        puVar38 = puVar24;
      }
      *puVar8 = *puVar38;
      puVar8 = puVar8 + 1;
      if (in_R8 == puVar31) {
        puVar31 = puVar28;
      }
      in_R8 = puVar38 + 1;
      puVar22 = puVar22 + -1;
    }
    if (7 < uVar21) {
      do {
        if (in_R8 == puVar31) {
          puVar31 = &UNK_003f2588;
          in_R8 = &UNK_003f2580;
        }
        *puVar8 = *in_R8;
        puVar38 = &UNK_003f2588;
        puVar42 = &UNK_003f2580;
        if (in_R8 + 1 != puVar31) {
          puVar38 = puVar31;
          puVar42 = in_R8 + 1;
        }
        puVar8[1] = *puVar42;
        puVar31 = &UNK_003f2588;
        puVar22 = &UNK_003f2580;
        if (puVar42 + 1 != puVar38) {
          puVar31 = puVar38;
          puVar22 = puVar42 + 1;
        }
        puVar8[2] = *puVar22;
        puVar38 = &UNK_003f2588;
        puVar42 = &UNK_003f2580;
        if (puVar22 + 1 != puVar31) {
          puVar38 = puVar31;
          puVar42 = puVar22 + 1;
        }
        puVar8[3] = *puVar42;
        puVar31 = &UNK_003f2588;
        puVar22 = &UNK_003f2580;
        if (puVar42 + 1 != puVar38) {
          puVar31 = puVar38;
          puVar22 = puVar42 + 1;
        }
        puVar8[4] = *puVar22;
        puVar38 = &UNK_003f2588;
        puVar42 = &UNK_003f2580;
        if (puVar22 + 1 != puVar31) {
          puVar38 = puVar31;
          puVar42 = puVar22 + 1;
        }
        puVar8[5] = *puVar42;
        puVar22 = &UNK_003f2588;
        puVar24 = &UNK_003f2580;
        if (puVar42 + 1 != puVar38) {
          puVar22 = puVar38;
          puVar24 = puVar42 + 1;
        }
        puVar8[6] = *puVar24;
        puVar31 = &UNK_003f2588;
        puVar38 = &UNK_003f2580;
        if (puVar24 + 1 != puVar22) {
          puVar31 = puVar22;
          puVar38 = puVar24 + 1;
        }
        in_R8 = puVar38 + 1;
        puVar8[7] = *puVar38;
        puVar8 = puVar8 + 8;
      } while (puVar8 != unaff_RBP + in_R10);
    }
    break;
  case 0xf:
    goto code_r0x01ec1497;
  case 0x10:
    goto code_r0x01ec14f9;
  }
code_r0x01ec1e4c:
  puVar38 = &UNK_006851e0;
  lVar23 = *(long *)(uVar20 + 0xa68);
  uVar11 = *(ulong *)(uVar20 + 0xa70);
  uVar7 = *(ulong *)(uVar20 + 0x4b5c8);
  if (uVar21 - 1 < 3) {
    uVar33 = 0;
    puVar38 = unaff_RBP;
  }
  else {
    uVar33 = 0;
    do {
      if (((ulong)puVar38 ^ uVar7) < uVar11) {
        *(undefined *)(lVar23 + ((ulong)puVar38 ^ uVar7)) = unaff_RBP[uVar33];
      }
      if (((ulong)(puVar38 + 1) ^ uVar7) < uVar11) {
        *(undefined *)(lVar23 + ((ulong)(puVar38 + 1) ^ uVar7)) = unaff_RBP[uVar33 + 1];
      }
      if (((ulong)(puVar38 + 2) ^ uVar7) < uVar11) {
        *(undefined *)(lVar23 + ((ulong)(puVar38 + 2) ^ uVar7)) = unaff_RBP[uVar33 + 2];
      }
      if (((ulong)(puVar38 + 3) ^ uVar7) < uVar11) {
        *(undefined *)(lVar23 + ((ulong)(puVar38 + 3) ^ uVar7)) = unaff_RBP[uVar33 + 3];
      }
      uVar33 = uVar33 + 4;
      puVar38 = puVar38 + 4;
    } while ((uStack_40 & 0xfffffffc) != uVar33);
    if ((ulong)(uStack_40 & 3) == 0) goto code_r0x01ec1f7f;
    puVar38 = unaff_RBP + uVar33;
  }
  uVar35 = 0;
  do {
    if (((ulong)(&UNK_006851e0 + uVar35 + uVar33) ^ uVar7) < uVar11) {
      *(undefined *)(lVar23 + ((ulong)(&UNK_006851e0 + uVar35 + uVar33) ^ uVar7)) = puVar38[uVar35];
    }
    uVar35 = uVar35 + 1;
  } while ((uStack_40 & 3) != uVar35);
code_r0x01ec1f7f:
  (*(code *)PTR_DAT_0415a198)(unaff_RBP);
code_r0x01ec1f8b:
  dVar46 = (double)(*(code *)PTR_exp2_0415f5f8)((double)(*(int *)(uVar20 + 0x4b5fc) + 2));
  auVar47._0_8_ = (double)CONCAT44(uStack_3c,uStack_40) / dVar46;
  auVar47._8_8_ = 0;
  auVar47 = vroundsd_avx(auVar47,auVar47,10);
  dVar46 = (double)(*(int *)(uVar20 + 0x4b5f4) + 1) + _UNK_003f22e0;
  dVar4 = (double)CONCAT44(uStack_3c,uStack_40) * _UNK_003f2028;
  dVar5 = auVar47._0_8_ * _UNK_003f1ef8;
  uVar11 = *(ulong *)(uVar20 + 0x4afb8);
  uVar7 = *(ulong *)(uVar20 + 0x4afa0);
  uVar33 = *(ulong *)(uVar20 + 0x4afa8);
  uVar34 = *(ulong *)(uVar20 + 0x4afb0) ^ uVar7;
  uVar35 = uVar11 ^ uVar33;
  *(ulong *)(uVar20 + 0x4afa8) = uVar33 ^ uVar34;
  *(ulong *)(uVar20 + 0x4afa0) = uVar7 ^ uVar35;
  *(ulong *)(uVar20 + 0x4afb0) = uVar34 ^ uVar33 << 0x11;
  *(ulong *)(uVar20 + 0x4afb8) = uVar35 >> 0x13 | uVar35 << 0x2d;
  dVar46 = (dVar5 + dVar46 * auVar47._0_8_ +
                    dVar4 * ((double)(*(int *)(uVar20 + 0x4b5f8) + 1) +
                            (double)(*(int *)(uVar20 + 0x4b600) + 1)) +
           (double)((uint)(uVar11 + uVar7 >> 0x29) + (int)uVar7 & 0xf)) * _UNK_003f2578;
  uVar11 = 0;
  if (0.0 <= dVar46) {
    uVar11 = (long)(dVar46 - _UNK_003f1dc8) & (long)dVar46 >> 0x3f | (long)dVar46;
  }
  uVar20 = 0xffffffffffffffff;
  if (dVar46 <= _UNK_003f0da8) {
    uVar20 = uVar11;
  }
  return uVar20;
code_r0x01ec1462:
  if (!bVar45) {
    puVar42 = in_R11;
  }
  iVar26 = (int)unaff_RBP;
  unaff_RBP = (undefined *)((ulong)unaff_RBP & 0xffffffff);
  puVar31[(long)puVar38] = *puVar42;
code_r0x01ec13c0:
  in_R10 = in_R10 + 1;
  uVar21 = (int)uVar11 + 1;
  uVar11 = (ulong)uVar21;
  if (iVar26 != (int)in_R10) {
    puVar38 = (undefined *)0x0;
    do {
      if (puVar22[(long)puVar38] == '\x03') {
        uVar21 = uVar21 & 0x7fff | uVar21 >> 3 & 0x18000;
        goto joined_r0x01ec1430;
      }
      puVar38 = puVar38 + 1;
    } while (puVar8 != puVar38);
    puVar38 = (undefined *)0x0;
code_r0x01ec13f0:
    if (puVar22[(long)puVar38] != '\x04') goto code_r0x01ec13f6;
    uVar21 = uVar21 & 0x1ffff;
joined_r0x01ec1430:
    puVar25 = (undefined *)(ulong)uVar21;
    goto joined_r0x01ec1430;
  }
  goto code_r0x01ec1f8b;
code_r0x01ec13f6:
  puVar38 = puVar38 + 1;
  if (puVar8 == puVar38) goto code_r0x01ec13fe;
  goto code_r0x01ec13f0;
code_r0x01ec13fe:
  puVar25 = (undefined *)(uVar11 & 0xffff);
joined_r0x01ec1430:
  if ((undefined *)(in_R10 ^ in_R9) < in_R8) goto code_r0x01ec1458;
  goto code_r0x01ec13c0;
code_r0x01ec1458:
  puVar38 = (undefined *)(in_R10 ^ in_R9);
  puVar42 = puVar28 + (long)puVar25;
  bVar45 = puVar25 < puVar24;
  goto code_r0x01ec1462;
  while (puVar38 = puVar38 + 1, puVar8 != puVar38) {
code_r0x01ec1240:
    if (puVar22[(long)puVar38] == '\x04') {
      param_1 = (undefined *)(ulong)((uint)param_1 & 0x1ffff);
      if (_UNK_006d0548 < param_1 + 4) {
        return 0;
      }
      goto code_r0x01ec12c7;
    }
  }
code_r0x01ec124e:
  param_1 = (undefined *)((ulong)param_1 & 0xffff);
  puVar22 = param_1 + 4;
code_r0x01ec1255:
  if (_UNK_006d0548 < puVar22) {
    return 0;
  }
code_r0x01ec12c7:
  uVar3 = *(undefined4 *)(param_1 + _UNK_006d0540);
  return (ulong)CONCAT13((char)uVar3,
                         CONCAT12((char)((uint)uVar3 >> 8),
                                  CONCAT11((char)((uint)uVar3 >> 0x10),(char)((uint)uVar3 >> 0x18)))
                        );
}

