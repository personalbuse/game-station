
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_020998a0(ulong ***param_1,ulong param_2,uint param_3,uint param_4)

{
  undefined1 auVar1 [16];
  int iVar2;
  int iVar3;
  code *pcVar4;
  undefined1 auVar5 [16];
  uint uVar6;
  uint uVar7;
  ulong **ppuVar8;
  undefined4 uVar9;
  uint uVar10;
  undefined4 *puVar11;
  ulong **ppuVar12;
  ulong **ppuVar13;
  undefined8 uVar14;
  ulong **ppuVar15;
  ulong uVar16;
  undefined1 uVar17;
  uint uVar18;
  ushort uVar19;
  uint uVar20;
  undefined *puVar21;
  uint uVar22;
  ulong ***pppuVar23;
  undefined *puVar24;
  long lVar25;
  ulong uVar26;
  ulong **unaff_R14;
  undefined8 ***pppuVar27;
  ulong **ppuVar28;
  undefined1 auVar29 [16];
  undefined1 auVar30 [64];
  undefined1 auVar31 [16];
  undefined8 uStack_c0;
  undefined8 ****ppppuStack_b8;
  undefined *puStack_b0;
  ulong *puStack_a8;
  undefined *puStack_a0;
  undefined8 ****ppppuStack_98;
  undefined *puStack_90;
  ulong ***pppuStack_88;
  long lStack_80;
  ulong uStack_78;
  ulong **ppuStack_70;
  ulong uStack_68;
  ulong **ppuStack_60;
  undefined8 ***pppuStack_58;
  ulong **ppuStack_50;
  ulong **ppuStack_48;
  ulong **ppuStack_40;
  undefined8 uStack_38;
  undefined1 extraout_var [56];
  
  uVar20 = (uint)(param_2 >> 2) & 0x3fff;
  ppuStack_60 = (ulong **)(ulong)uVar20;
  if (uVar20 - 1 < 2) {
    if (*(char *)((long)param_1 + 0xa1c) == '\0') {
      *(uint *)((long)param_1 + (long)ppuStack_60 * 4 + 0x9b8) =
           param_3 & param_4 | ~param_4 & *(uint *)((long)param_1 + (long)ppuStack_60 * 4 + 0x9b8);
      return;
    }
    return;
  }
  uStack_68 = param_2;
  if (ppuStack_60 != (ulong **)0x0) {
    if (uVar20 == 4) {
      uVar20 = param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0x139);
      *(uint *)(param_1 + 0x139) = uVar20;
      if (uVar20 == 0xffffffff) {
        *(undefined1 *)((long)param_1 + 0xa1c) = 1;
        return;
      }
      if (uVar20 == 0x4f434b5f) {
        *(undefined1 *)((long)param_1 + 0xa1c) = 0;
        return;
      }
      return;
    }
    param_4 = param_4 & param_3;
    if ((param_4 ^ 0xd800) - 0x110000 < 0xffef0800) {
      (*(code *)PTR_DAT_0415a200)(&UNK_04018a58);
    }
    pppuStack_88 = (ulong ***)CONCAT44(pppuStack_88._4_4_,param_4);
    ppppuStack_b8 = (undefined8 ****)&ppuStack_60;
    puStack_b0 = PTR_DAT_0415a248;
    puStack_a8 = &uStack_68;
    puStack_a0 = PTR_DAT_0415b588;
    ppppuStack_98 = &pppuStack_88;
    puStack_90 = PTR_DAT_0415abb8;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f8dc,&ppppuStack_b8,&UNK_04018a40);
LAB_0209a244:
    (*(code *)PTR_DAT_0415a200)(&UNK_04018a28);
LAB_0209a251:
    pppuStack_88 = (ulong ***)CONCAT44(pppuStack_88._4_4_,param_4);
    ppppuStack_b8 = &pppuStack_88;
    puStack_b0 = PTR_DAT_0415abb8;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_003cbaba,&ppppuStack_b8,&UNK_04018a10);
code_r0x0209a284:
    ppppuStack_b8 = (undefined8 ****)((long)param_1 + 0x9bc);
    puStack_b0 = PTR_DAT_0415abe8;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_003c0c04,&ppppuStack_b8,&UNK_040189f8);
code_r0x0209a2b5:
    ppppuStack_b8 = &pppuStack_88;
    puStack_b0 = PTR_DAT_0415b588;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f8b1,&ppppuStack_b8,&UNK_040189c8);
LAB_0209a315:
                    /* WARNING: Does not return */
    pcVar4 = (code *)invalidInstructionException();
    (*pcVar4)();
  }
  if (*(char *)((long)param_1 + 0xa1c) != '\0') {
    return;
  }
  param_4 = param_4 & param_3;
  if ((param_4 ^ 0xd800) - 0x110000 < 0xffef0800) goto LAB_0209a244;
  switch(param_4) {
  case 0x25:
    if (*(int *)((long)param_1 + 0x9bc) == 0) {
      *(undefined4 *)(param_1 + 0x138) = 0xce40000;
      return;
    }
    goto code_r0x0209a284;
  default:
    goto LAB_0209a251;
  case 0x43:
    uVar20 = *(uint *)((long)param_1 + 0x9bc);
    if (uVar20 == 6) {
      *(undefined1 *)(param_1 + 0x9680) = 0;
      ppuVar28 = (ulong **)(ulong)*(uint *)(param_1 + 0x138);
      switch(ppuVar28) {
      case (ulong **)0x0:
        ppuVar13 = (ulong **)0x1;
        goto code_r0x0209a15f;
      case (ulong **)0x1:
        uVar17 = 0;
        break;
      case (ulong **)0x2:
        uVar17 = 1;
        break;
      case (ulong **)0x3:
        uVar17 = 2;
        break;
      case (ulong **)0x4:
        uVar17 = 5;
        break;
      case (ulong **)0x5:
        uVar17 = 3;
        break;
      case (ulong **)0x6:
        uVar17 = 4;
        break;
      default:
        ppppuStack_b8 = (undefined8 ****)(param_1 + 0x138);
        puStack_b0 = PTR_DAT_0415abe8;
        (*(code *)PTR_DAT_0415a6f0)(&UNK_003e71c3,&ppppuStack_b8,&UNK_04018968);
code_r0x0209a348:
        (*(code *)PTR_DAT_0415a238)(unaff_R14);
        goto code_r0x0209a358;
      }
      ppuVar13 = (ulong **)func_0x0205e750();
      *(undefined1 *)ppuVar13 = uVar17;
      ppuVar28 = (ulong **)0x1;
code_r0x0209a15f:
      if (param_1[0x964f] != (ulong **)0x0) {
        (*(code *)PTR_DAT_0415a198)(param_1[0x9650]);
      }
      param_1[0x964f] = ppuVar28;
      param_1[0x9650] = ppuVar13;
      param_1[0x9651] = ppuVar28;
      func_0x01ec0410(param_1);
      uVar20 = *(uint *)((long)param_1 + 0x9bc);
    }
    if (uVar20 < 0xf) {
      uVar9 = *(undefined4 *)((long)param_1 + (ulong)uVar20 * 4 + 0x9d4);
      *(undefined4 *)((long)param_1 + (ulong)uVar20 * 4 + 0x9d4) = *(undefined4 *)(param_1 + 0x138);
      *(undefined4 *)(param_1 + 0x138) = uVar9;
      return;
    }
    goto code_r0x0209a36a;
  case 0x49:
    *(undefined4 *)(param_1 + 0x142) = *(undefined4 *)((long)param_1 + 0x9bc);
    break;
  case 0x4d:
    uVar20 = *(uint *)((long)param_1 + 0x9bc) & 0x1fffffff;
    pppuVar27 = (undefined8 ***)(ulong)uVar20;
    if (param_1[0x96ab] == (ulong **)0x0) {
      return;
    }
    uVar22 = *(uint *)(param_1 + 0x138);
    uVar10 = uVar22 & 0xffffff;
    pppuStack_58 = pppuVar27;
    auVar30._0_8_ = func_0x02059890(&pppuStack_88,(ulong)uVar10);
    auVar30._8_56_ = extraout_var;
    if (uVar20 < *(uint *)(param_1 + 0x163)) {
      if (uVar10 != 0) {
        if (uVar10 == 1) {
          uVar16 = 0;
        }
        else {
          uVar26 = 0;
          do {
            uVar16 = uVar26;
            if (uVar16 < uStack_78) {
              ppuVar28 = (ulong **)((long)pppuVar27 + uVar16 ^ (ulong)param_1[0x96b9]);
              puVar24 = (undefined *)((long)param_1[0x14d] + (long)ppuVar28);
              if (param_1[0x14e] <= ppuVar28) {
                puVar24 = &UNK_003698f0;
              }
              *(undefined *)(lStack_80 + uVar16) = *puVar24;
            }
            if (uVar16 + 1 < uStack_78) {
              ppuVar28 = (ulong **)((long)pppuVar27 + uVar16 + 1 ^ (ulong)param_1[0x96b9]);
              puVar24 = (undefined *)((long)param_1[0x14d] + (long)ppuVar28);
              if (param_1[0x14e] <= ppuVar28) {
                puVar24 = &UNK_003698f0;
              }
              *(undefined *)(lStack_80 + 1 + uVar16) = *puVar24;
            }
            uVar26 = uVar16 + 2;
          } while (uVar16 + 2 != (ulong)(uVar22 & 0xfffffe));
          if ((uVar22 & 1) == 0) goto code_r0x0209a0ec;
          uVar16 = uVar16 + 2;
        }
        if (uVar16 < uStack_78) {
          ppuVar28 = (ulong **)((long)pppuVar27 + uVar16 ^ (ulong)param_1[0x96b9]);
          puVar24 = &UNK_003698f0;
          if (ppuVar28 < param_1[0x14e]) {
            puVar24 = (undefined *)((long)param_1[0x14d] + (long)ppuVar28);
          }
          *(undefined *)(lStack_80 + uVar16) = *puVar24;
        }
      }
    }
    else {
      if (0xfbfffff < uVar20 + 0xf0000000) {
        ppppuStack_b8 = &pppuStack_58;
        puStack_b0 = PTR_DAT_0415b588;
        (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f886,&ppppuStack_b8,&UNK_040189b0);
        goto LAB_0209a315;
      }
      if (uVar10 != 0) {
        uVar26 = 0;
        auVar29 = vpcmpeqd_avx(auVar30._0_16_,auVar30._0_16_);
        do {
          uVar22 = (int)uVar26 + uVar20 & 0xfffffff;
          ppuVar28 = (ulong **)(ulong)uVar22;
          if (param_1[0x967e] == (ulong **)0x0) {
            puVar24 = (undefined *)0x0;
          }
          else {
            uVar16 = (ulong)((long)ppuVar28 * -0xeca8515d19d563b) >> 0x26 |
                     (long)ppuVar28 * -0x57467558ec000000;
            auVar31[0] = (byte)((ulong)((long)ppuVar28 * -0x57467558ec000000) >> 0x39);
            auVar31[1] = auVar31[0];
            auVar31[2] = auVar31[0];
            auVar31[3] = auVar31[0];
            auVar31[4] = auVar31[0];
            auVar31[5] = auVar31[0];
            auVar31[6] = auVar31[0];
            auVar31[7] = auVar31[0];
            auVar31[8] = auVar31[0];
            auVar31[9] = auVar31[0];
            auVar31[10] = auVar31[0];
            auVar31[0xb] = auVar31[0];
            auVar31[0xc] = auVar31[0];
            auVar31[0xd] = auVar31[0];
            auVar31[0xe] = auVar31[0];
            auVar31[0xf] = auVar31[0];
            lVar25 = 0;
            while( true ) {
              uVar16 = uVar16 & (ulong)param_1[0x967c];
              auVar1 = *(undefined1 (*) [16])((long)param_1[0x967b] + uVar16);
              auVar5 = vpcmpeqb_avx(auVar1,auVar31);
              uVar19 = (ushort)(SUB161(auVar5 >> 7,0) & 1) |
                       (ushort)(SUB161(auVar5 >> 0xf,0) & 1) << 1 |
                       (ushort)(SUB161(auVar5 >> 0x17,0) & 1) << 2 |
                       (ushort)(SUB161(auVar5 >> 0x1f,0) & 1) << 3 |
                       (ushort)(SUB161(auVar5 >> 0x27,0) & 1) << 4 |
                       (ushort)(SUB161(auVar5 >> 0x2f,0) & 1) << 5 |
                       (ushort)(SUB161(auVar5 >> 0x37,0) & 1) << 6 |
                       (ushort)(SUB161(auVar5 >> 0x3f,0) & 1) << 7 |
                       (ushort)(SUB161(auVar5 >> 0x47,0) & 1) << 8 |
                       (ushort)(SUB161(auVar5 >> 0x4f,0) & 1) << 9 |
                       (ushort)(SUB161(auVar5 >> 0x57,0) & 1) << 10 |
                       (ushort)(SUB161(auVar5 >> 0x5f,0) & 1) << 0xb |
                       (ushort)(SUB161(auVar5 >> 0x67,0) & 1) << 0xc |
                       (ushort)(SUB161(auVar5 >> 0x6f,0) & 1) << 0xd |
                       (ushort)(SUB161(auVar5 >> 0x77,0) & 1) << 0xe |
                       (ushort)(byte)(auVar5[0xf] >> 7) << 0xf;
              uVar18 = (uint)uVar19;
              while (uVar19 != 0) {
                uVar6 = 0;
                for (uVar7 = uVar18; (uVar7 & 1) == 0; uVar7 = uVar7 >> 1 | 0x80000000) {
                  uVar6 = uVar6 + 1;
                }
                ppuVar13 = param_1[0x967b] + -(uVar6 + uVar16 & (ulong)param_1[0x967c]);
                if (*(uint *)(ppuVar13 + -1) == uVar22) goto code_r0x02099ed4;
                uVar19 = (ushort)(uVar18 - 1) & (ushort)uVar18;
                uVar18 = CONCAT22((short)(uVar18 - 1 >> 0x10),uVar19);
              }
              auVar1 = vpcmpeqb_avx(auVar1,auVar29);
              if ((((((((((((((((SUB161(auVar1 >> 7,0) & 1) != 0 ||
                               (SUB161(auVar1 >> 0xf,0) & 1) != 0) ||
                              (SUB161(auVar1 >> 0x17,0) & 1) != 0) ||
                             (SUB161(auVar1 >> 0x1f,0) & 1) != 0) ||
                            (SUB161(auVar1 >> 0x27,0) & 1) != 0) ||
                           (SUB161(auVar1 >> 0x2f,0) & 1) != 0) ||
                          (SUB161(auVar1 >> 0x37,0) & 1) != 0) ||
                         (SUB161(auVar1 >> 0x3f,0) & 1) != 0) || (SUB161(auVar1 >> 0x47,0) & 1) != 0
                        ) || (SUB161(auVar1 >> 0x4f,0) & 1) != 0) ||
                      (SUB161(auVar1 >> 0x57,0) & 1) != 0) || (SUB161(auVar1 >> 0x5f,0) & 1) != 0)
                    || (SUB161(auVar1 >> 0x67,0) & 1) != 0) || (SUB161(auVar1 >> 0x6f,0) & 1) != 0)
                  || (SUB161(auVar1 >> 0x77,0) & 1) != 0) || auVar1[0xf] < '\0') break;
              uVar16 = uVar16 + lVar25 + 0x10;
              lVar25 = lVar25 + 0x10;
            }
            ppuVar13 = (ulong **)0x0;
code_r0x02099ed4:
            puVar24 = (undefined *)((long)ppuVar13 + -4);
            if (ppuVar13 == (ulong **)0x0) {
              puVar24 = (undefined *)0x0;
            }
          }
          if (uVar26 < uStack_78) {
            puVar21 = (undefined *)((long)param_1[0x128] + (long)ppuVar28);
            if (param_1[0x129] <= ppuVar28) {
              puVar21 = &UNK_003698f0;
            }
            if (puVar24 != (undefined *)0x0) {
              puVar21 = puVar24;
            }
            *(undefined *)(lStack_80 + uVar26) = *puVar21;
          }
          uVar26 = uVar26 + 1;
        } while (uVar26 != uVar10);
      }
    }
code_r0x0209a0ec:
    puStack_a8 = (ulong *)uStack_78;
    ppppuStack_b8 = (undefined8 ****)pppuStack_88;
    puStack_b0 = (undefined *)lStack_80;
    puStack_a0 = (undefined *)
                 (CONCAT44(*(uint *)(param_1 + 0x138),*(uint *)(param_1 + 0x138) >> 0x18) &
                 0xffffffffffffff);
    func_0x020d3a20(param_1 + 0x96ab,&ppppuStack_b8);
    break;
  case 0x53:
    func_0x0209a3c0(param_1);
    iVar2 = *(int *)(param_1 + 0x138);
    if (iVar2 << 9 != 0) {
      uVar20 = *(uint *)((long)param_1 + 0x9bc);
      iVar3 = *(int *)(param_1 + 0x142);
      uVar26 = 0;
      do {
        uVar9 = FUN_01e836a0(param_1,(uVar20 & 0x1fffffff) + uVar26,4,0);
        if ((ulong **)((uint)(iVar3 << 9) + uVar26 + 4) <= param_1[0x9679]) {
          *(uint *)((long)param_1[0x9678] + uVar26 + (uint)(iVar3 << 9)) =
               CONCAT13((char)uVar9,
                        CONCAT12((char)((uint)uVar9 >> 8),
                                 CONCAT11((char)((uint)uVar9 >> 0x10),(char)((uint)uVar9 >> 0x18))))
          ;
        }
        uVar26 = uVar26 + 4;
      } while (uVar26 < (uint)(iVar2 << 9));
    }
    *(undefined1 *)(param_1 + 0x967a) = 1;
    param_1[0x9353] = (ulong **)((long)param_1[0x9524] + (long)param_1[0x91b6]);
    *(undefined1 *)(param_1 + 0x9354) = 1;
    param_1[0x91b7] = (ulong **)0xffffffffffffffff;
    ppuVar28 = (ulong **)0xffffffffffffffff;
    if ((*(char *)(param_1 + 0x933c) != '\0') &&
       (ppuVar13 = param_1[0x933b], ppuVar13 != (ulong **)0xffffffffffffffff)) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x0;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x933e) == '\x01') && (ppuVar13 = param_1[0x933d], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x1;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9340) == '\x01') && (ppuVar13 = param_1[0x933f], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x2;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9342) == '\x01') && (ppuVar13 = param_1[0x9341], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x3;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9344) == '\x01') && (ppuVar13 = param_1[0x9343], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x4;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9346) == '\x01') && (ppuVar13 = param_1[0x9345], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x5;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9348) == '\x01') && (ppuVar13 = param_1[0x9347], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x6;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x934a) == '\x01') && (ppuVar13 = param_1[0x9349], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x7;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x934c) == '\x01') && (ppuVar13 = param_1[0x934b], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x8;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x934e) == '\x01') && (ppuVar13 = param_1[0x934d], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0x9;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9350) == '\x01') && (ppuVar13 = param_1[0x934f], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0xa;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9352) == '\x01') && (ppuVar13 = param_1[0x9351], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0xb;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9354) == '\x01') && (ppuVar13 = param_1[0x9353], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0xc;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9356) == '\x01') && (ppuVar13 = param_1[0x9355], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0xd;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x9358) == '\x01') && (ppuVar13 = param_1[0x9357], ppuVar13 < ppuVar28)
       ) {
      param_1[0x91b7] = ppuVar13;
      param_1[0x91b8] = (ulong **)0xe;
      ppuVar28 = ppuVar13;
    }
    if ((*(char *)(param_1 + 0x935a) == '\x01') && (param_1[0x9359] < ppuVar28)) {
      param_1[0x91b7] = param_1[0x9359];
      param_1[0x91b8] = (ulong **)0xf;
    }
    return;
  case 0x55:
  case 0x77:
    *(undefined4 *)((long)param_1 + 0x9bc) = 0;
    break;
  case 0x56:
    *(undefined8 *)((long)param_1 + 0x9bc) = 0x200020014;
    break;
  case 0x57:
    uVar26 = (ulong)*(uint *)((long)param_1 + 0x9bc);
    unaff_R14 = (ulong **)0x0;
    do {
      uVar9 = FUN_01e836a0(param_1,uVar26,4,0);
      if (param_1[0x132] <= unaff_R14) goto code_r0x0209a348;
      *(undefined4 *)((long)param_1[0x131] + (long)unaff_R14 * 4) = uVar9;
      unaff_R14 = (ulong **)((long)unaff_R14 + 1);
      uVar26 = uVar26 + 4;
    } while (unaff_R14 != (ulong **)0x100);
    break;
  case 0x69:
    if (*(uint *)(param_1 + 0x138) < 2) {
      return;
    }
    param_1 = param_1 + 0x138;
    puStack_b0 = PTR_DAT_0415abe8;
    ppppuStack_b8 = (undefined8 ****)param_1;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00399c5d,&ppppuStack_b8,&UNK_04018998);
  case 99:
    if (0xe < (ulong)*(uint *)((long)param_1 + 0x9bc)) {
code_r0x0209a358:
      (*(code *)PTR_DAT_0415a238)();
code_r0x0209a36a:
      uVar14 = (*(code *)PTR_DAT_0415a238)();
      if (ppuStack_70 != (ulong **)0x0) {
        (*(code *)PTR_DAT_0415a198)(uStack_c0);
      }
      func_0x03fdfb90(uVar14);
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    *(undefined4 *)(param_1 + 0x138) =
         *(undefined4 *)((long)param_1 + (ulong)*(uint *)((long)param_1 + 0x9bc) * 4 + 0x9d4);
    break;
  case 0x6d:
    uVar20 = *(uint *)((long)param_1 + 0x9bc);
    uVar10 = uVar20 & 0x1fffffff;
    pppuStack_88 = (ulong ***)(ulong)uVar10;
    uVar22 = *(uint *)(param_1 + 0x138);
    uVar18 = uVar22 & 0xffffff;
    ppuStack_70 = param_1[0x133];
    ppuVar28 = param_1[0x134];
    ppuVar13 = param_1[0x135];
    param_1[0x133] = (ulong **)0x0;
    param_1[0x134] = (ulong **)0x1;
    param_1[0x135] = (ulong **)0x0;
    ppuVar8 = (ulong **)0x0;
    if (uVar10 < *(uint *)(param_1 + 0x163)) {
      ppuStack_60 = ppuVar8;
      if (uVar18 != 0) {
        if (uVar18 == 1) {
          ppuVar15 = (ulong **)0x0;
        }
        else {
          ppuVar15 = (ulong **)0x0;
          pppuVar23 = pppuStack_88;
          do {
            if ((ulong **)((ulong)param_1[0x96b9] ^ (ulong)pppuVar23) < param_1[0x14e]) {
              puVar24 = (undefined *)((long)ppuVar28 + (long)ppuVar15);
              if (ppuVar13 <= ppuVar15) {
                puVar24 = &UNK_003698f0;
              }
              *(undefined *)
               ((long)param_1[0x14d] + (long)((ulong)param_1[0x96b9] ^ (ulong)pppuVar23)) = *puVar24
              ;
            }
            ppuVar12 = (ulong **)((long)pppuVar23 + 1U ^ (ulong)param_1[0x96b9]);
            if (ppuVar12 < param_1[0x14e]) {
              puVar24 = (undefined *)((long)ppuVar28 + 1 + (long)ppuVar15);
              if (ppuVar13 <= (ulong **)((long)ppuVar15 + 1U)) {
                puVar24 = &UNK_003698f0;
              }
              *(undefined *)((long)param_1[0x14d] + (long)ppuVar12) = *puVar24;
            }
            ppuVar15 = (ulong **)((long)ppuVar15 + 2);
            pppuVar23 = (ulong ***)((long)pppuVar23 + 2);
          } while ((ulong **)(ulong)(uVar22 & 0xfffffe) != ppuVar15);
          if ((uVar22 & 1) == 0) goto code_r0x02099fe1;
        }
        ppuVar12 = (ulong **)((long)pppuStack_88 + (long)ppuVar15 ^ (ulong)param_1[0x96b9]);
        if (ppuVar12 < param_1[0x14e]) {
          puVar24 = &UNK_003698f0;
          if (ppuVar15 < ppuVar13) {
            puVar24 = (undefined *)((long)ppuVar28 + (long)ppuVar15);
          }
          *(undefined *)((long)param_1[0x14d] + (long)ppuVar12) = *puVar24;
        }
      }
code_r0x02099fe1:
      if (*(int *)(param_1 + 0x143) != 0) {
        *(undefined8 *)((long)param_1 + 0xa14) = 0;
        param_1[0x136] = (ulong **)((long)param_1[0x9524] + 0x2dc6c);
      }
      if (ppuStack_70 == (ulong **)0x0) {
        return;
      }
      (*(code *)PTR_DAT_0415a198)(ppuVar28);
      return;
    }
    if (uVar10 + 0xf0000000 < 0xfc00000) {
      ppuStack_60 = ppuVar8;
      if (uVar18 != 0) {
        ppuVar15 = (ulong **)0x0;
        do {
          puVar24 = (undefined *)((long)ppuVar28 + (long)ppuVar15);
          if (ppuVar13 <= ppuVar15) {
            puVar24 = &UNK_003698f0;
          }
          func_0x02197b60(param_1 + 0x967b,uVar20 + (int)ppuVar15 & 0xfffffff,*puVar24);
          ppuVar15 = (ulong **)((long)ppuVar15 + 1);
        } while ((ulong **)(ulong)uVar18 != ppuVar15);
      }
      goto code_r0x02099fe1;
    }
    goto code_r0x0209a2b5;
  case 0x73:
    func_0x0209a3c0(param_1);
    iVar2 = *(int *)(param_1 + 0x138);
    if (iVar2 << 9 != 0) {
      uVar20 = *(uint *)((long)param_1 + 0x9bc);
      iVar3 = *(int *)(param_1 + 0x142);
      uVar26 = 0;
      do {
        puVar11 = (undefined4 *)((uint)(iVar3 << 9) + uVar26 + (long)param_1[0x9678]);
        if (param_1[0x9679] < (ulong **)((uint)(iVar3 << 9) + uVar26 + 4)) {
          puVar11 = (undefined4 *)&UNK_003332b0;
        }
        uVar9 = *puVar11;
        FUN_01e830b0(param_1,(uVar20 & 0x1fffffff) + uVar26,
                     CONCAT13((char)uVar9,
                              CONCAT12((char)((uint)uVar9 >> 8),
                                       CONCAT11((char)((uint)uVar9 >> 0x10),
                                                (char)((uint)uVar9 >> 0x18)))),0xffffffff,0);
        uVar26 = uVar26 + 4;
      } while (uVar26 < (uint)(iVar2 << 9));
    }
    break;
  case 0x75:
    if ((((*(int *)(param_1 + 0x143) == 0) &&
         (ppuVar28 = param_1[0x136], ppuVar13 = param_1[0x9524],
         0x2dc6c < (ulong)((long)ppuVar28 - (long)ppuVar13) ||
         (ppuVar28 < param_1[0x9524] || ppuVar28 == ppuVar13))) &&
        (ppuVar28 = param_1[0x96ac], ppuVar28 != (ulong **)0x0)) &&
       (func_0x0205de70(&ppuStack_50,ppuVar28,ppuVar28 + 0x34),
       ppuStack_50 != (ulong **)0xffffffffffffffff)) {
      auVar29._0_4_ = (uint)uStack_38 & _UNK_003309f0;
      auVar29._4_4_ = (uint)((ulong)uStack_38 >> 0x20) & _UNK_003309f4;
      auVar29._8_8_ = 0;
      uVar14 = vmovlps_avx(auVar29);
      *(undefined8 *)((long)param_1 + 0xa14) = uVar14;
      if (param_1[0x133] != (ulong **)0x0) {
        (*(code *)PTR_DAT_0415a198)(param_1[0x134]);
      }
      param_1[0x135] = ppuStack_40;
      param_1[0x133] = ppuStack_50;
      param_1[0x134] = ppuStack_48;
    }
    *(undefined8 *)((long)param_1 + 0x9bc) = *(undefined8 *)((long)param_1 + 0xa14);
  }
  return;
}

