
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [16]
FUN_02096850(long param_1,undefined8 param_2,char *param_3,ulong param_4,undefined8 param_5,
            ulong *param_6)

{
  long *plVar1;
  undefined2 uVar2;
  long lVar3;
  code *pcVar4;
  uint uVar5;
  uint uVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  undefined **ppuVar18;
  ulong *puVar19;
  undefined1 uVar20;
  char cVar21;
  short sVar22;
  ushort uVar23;
  int iVar24;
  undefined8 in_RAX;
  ulong *puVar25;
  undefined8 *puVar26;
  long lVar27;
  ulong uVar28;
  uint uVar29;
  ulong *puVar30;
  long extraout_RDX;
  byte *pbVar31;
  long unaff_RBP;
  undefined8 uVar32;
  undefined *puVar33;
  ulong uVar34;
  ulong uVar35;
  ulong uVar36;
  ulong uVar37;
  ulong *unaff_R12;
  ulong uVar38;
  undefined **unaff_R14;
  long lVar39;
  bool bVar40;
  byte bVar41;
  undefined1 auVar42 [16];
  undefined1 auVar43 [16];
  undefined1 auVar44 [64];
  undefined1 auVar45 [16];
  undefined1 in_ZMM2 [64];
  undefined1 auVar46 [64];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar49 [16];
  long lStack_d8;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined1 auStack_b8 [16];
  undefined4 uStack_a8;
  undefined1 uStack_a4;
  undefined *puStack_a0;
  ulong *puStack_98;
  ulong uStack_90;
  ulong *puStack_88;
  long lStack_80;
  undefined *puStack_78;
  undefined *puStack_70;
  undefined1 auStack_68 [16];
  ulong uStack_50;
  undefined1 auStack_48 [16];
  
  if (param_4 == 0) {
    (*(code *)PTR_DAT_0415a238)(0,0,&UNK_04018518);
    param_6 = unaff_R12;
code_r0x0209784d:
    uVar28 = 0x10;
    goto LAB_02097927;
  }
  uVar32 = CONCAT71((int7)((ulong)in_RAX >> 8),1);
  uVar28 = CONCAT71((int7)((ulong)param_2 >> 8),0x40);
  switch(*param_3) {
  case '\0':
    if (*(char *)(param_1 + 0xb8c) == '\x02') {
      *(undefined1 *)(param_1 + 0xb8a) = 1;
      *(undefined1 *)(param_1 + 0xb8c) = 1;
    }
    else if ((*(byte *)(param_1 + 0xb88) & *(char *)(param_1 + 0xb8a) == '\x01') == 0) {
      if (*(byte *)(param_1 + 0xb88) == 0 && *(char *)(param_1 + 0xb8a) == '\x05') {
        *(undefined2 *)(param_1 + 0xb89) = 0;
      }
    }
    else {
      *(undefined2 *)(param_1 + 0xb89) = 0x500;
    }
    uStack_c8._0_3_ = CONCAT12(*(undefined1 *)(param_1 + 0xb89),0x100);
    goto LAB_02096f35;
  case '\x01':
    break;
  case '\x02':
  case '\x03':
  case '\x04':
  case '\x05':
  case '\x06':
  case '\a':
  case '\b':
    goto LAB_02097712;
  case '\t':
    auVar42._8_8_ = 0;
    auVar42._0_8_ = *(ulong *)(param_1 + 0x4af88);
    auVar43._8_8_ = 0;
    auVar43._0_8_ = _DAT_00328290;
    auVar48 = vunpcklps_avx(auVar42,auVar43);
    auVar45 = vsubpd_avx(auVar48,_DAT_00326090);
    auVar48 = vshufpd_avx(auVar45,auVar45,1);
    auVar47._8_8_ = 0;
    auVar47._0_8_ = *(ulong *)(param_1 + 0x48db0);
    auVar7 = vunpcklps_avx(auVar47,auVar43);
    auVar8 = vsubpd_avx(auVar7,_DAT_00326090);
    auVar7 = vshufpd_avx(auVar8,auVar8,1);
    sVar22 = func_0x0219c090((auVar48._0_8_ + auVar45._0_8_) / (auVar7._0_8_ + auVar8._0_8_),
                             *(undefined8 *)(param_1 + 0xb28),*(undefined8 *)(param_1 + 0xb30));
    uStack_a4 = 0;
    uStack_c8 = (undefined **)(ulong)CONCAT16(sVar22 != 0x7fff,0xf008000);
    uStack_c0 = (undefined *)CONCAT26(sVar22,0x80040bb80bb8);
    auStack_b8._4_4_ = _UNK_00339020;
    auStack_b8._0_4_ = _UNK_00339020;
    auStack_b8._8_4_ = _UNK_00339020;
    auStack_b8._12_4_ = _UNK_00339020;
    uStack_a8 = 0x400000;
    uStack_a4 = func_0x0212bde0(&uStack_c8,0x24);
    puVar25 = (ulong *)0x25;
    if (param_6 < (ulong *)0x25) {
      puVar25 = param_6;
    }
    (*(code *)PTR_memcpy_0415a260)(param_5,&uStack_c8,puVar25);
    *(undefined1 *)(param_1 + 0xb8a) = 1;
    break;
  case '\n':
    if (param_4 < 0x17) goto LAB_02097712;
    bVar41 = *(byte *)(param_1 + 0xb8b);
    uVar34 = (ulong)bVar41;
    if (0x1e < uVar34) goto LAB_02097712;
    if (uVar34 == 0) {
      auVar48._0_12_ = ZEXT812(0);
      auVar48._12_4_ = 0;
      *(undefined1 (*) [32])(param_1 + 0xb68) = ZEXT1632(auVar48);
      *(undefined1 (*) [32])(param_1 + 0xb58) = ZEXT1632(auVar48);
      *(undefined1 (*) [32])(param_1 + 0xb38) = ZEXT1632(auVar48);
    }
    *(undefined4 *)(param_1 + 0xb48 + uVar34 * 2) = *(undefined4 *)(param_3 + 0x13);
    uVar32 = *(undefined8 *)(param_3 + 0xb);
    puVar26 = (undefined8 *)(param_1 + 0xb38 + uVar34 * 2);
    *puVar26 = *(undefined8 *)(param_3 + 3);
    puVar26[1] = uVar32;
    *(byte *)(param_1 + 0xb8b) = bVar41 + 10;
    uVar20 = func_0x0212bde0(param_3 + 3,0x14);
    uStack_c8 = (undefined **)CONCAT71(uStack_c8._1_7_,uVar20);
    (*(code *)PTR_memcpy_0415a260)(param_5,&uStack_c8,param_6 != (ulong *)0x0);
    *(undefined1 *)(param_1 + 0xb89) = 0;
    break;
  case '\v':
    bVar41 = *(byte *)(param_1 + 0xb8a);
    if (*(char *)(param_1 + 0xb8c) == '\0') {
      bVar41 = 0;
    }
    puStack_a0._0_2_ = (ushort)bVar41;
    unaff_R14 = &puStack_a0;
    uVar20 = func_0x0212bde0(unaff_R14,2);
    ppuVar18 = uStack_c8;
    uStack_c8._3_5_ = SUB85(ppuVar18,3);
    uStack_c8._0_3_ = CONCAT12(uVar20,(ushort)bVar41);
    puVar25 = (ulong *)0x3;
    if (param_6 < (ulong *)0x3) {
      puVar25 = param_6;
    }
    (*(code *)PTR_memcpy_0415a260)(param_5,&uStack_c8,puVar25);
    lStack_d8 = param_1;
    if (*(char *)(param_1 + 0xb8b) != '\0') {
      if (*(short *)(param_1 + 0xb38) == 0) {
        param_4 = (ulong)*(ushort *)(param_1 + 0xb3a);
        if (*(ushort *)(param_1 + 0xb3a) == 0) {
          param_4 = (ulong)*(ushort *)(param_1 + 0xb3c);
          if (*(ushort *)(param_1 + 0xb3c) == 0) {
            uVar23 = *(ushort *)(param_1 + 0xb3e);
            uVar28 = (ulong)uVar23;
            if (uVar23 != 0) {
              if (uVar23 == 3) goto LAB_02096fea;
              goto LAB_020975ee;
            }
            param_4 = (ulong)*(ushort *)(param_1 + 0xb40);
            if (*(ushort *)(param_1 + 0xb40) == 0) {
              param_4 = (ulong)*(ushort *)(param_1 + 0xb42);
              if (*(ushort *)(param_1 + 0xb42) == 0) {
                param_4 = (ulong)*(ushort *)(param_1 + 0xb44);
                if (*(ushort *)(param_1 + 0xb44) == 0) {
                  param_4 = (ulong)*(ushort *)(param_1 + 0xb46);
                  if (*(ushort *)(param_1 + 0xb46) == 0) {
                    param_4 = (ulong)*(ushort *)(param_1 + 0xb48);
                    if (*(ushort *)(param_1 + 0xb48) == 0) {
                      param_4 = (ulong)*(ushort *)(param_1 + 0xb4a);
                      if (*(ushort *)(param_1 + 0xb4a) == 0) {
                        param_4 = (ulong)*(ushort *)(param_1 + 0xb4c);
                        if (*(ushort *)(param_1 + 0xb4c) == 0) {
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb4e);
                          if (*(ushort *)(param_1 + 0xb4e) != 0) {
                            uVar28 = 0xb;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb50);
                          if (*(ushort *)(param_1 + 0xb50) != 0) {
                            uVar28 = 0xc;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb52);
                          if (*(ushort *)(param_1 + 0xb52) != 0) {
                            uVar28 = 0xd;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb54);
                          if (*(ushort *)(param_1 + 0xb54) != 0) {
                            uVar28 = 0xe;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb56);
                          if (*(ushort *)(param_1 + 0xb56) != 0) {
                            uVar28 = 0xf;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb58);
                          if (*(ushort *)(param_1 + 0xb58) != 0) goto code_r0x0209784d;
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb5a);
                          if (*(ushort *)(param_1 + 0xb5a) != 0) {
                            uVar28 = 0x11;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb5c);
                          if (*(ushort *)(param_1 + 0xb5c) != 0) {
                            uVar28 = 0x12;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb5e);
                          if (*(ushort *)(param_1 + 0xb5e) != 0) goto code_r0x02097896;
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb60);
                          if (*(ushort *)(param_1 + 0xb60) != 0) goto code_r0x020978b2;
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb62);
                          if (*(ushort *)(param_1 + 0xb62) != 0) {
                            uVar28 = 0x15;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb64);
                          if (*(ushort *)(param_1 + 0xb64) != 0) {
                            uVar28 = 0x16;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb66);
                          if (*(ushort *)(param_1 + 0xb66) != 0) {
                            uVar28 = 0x17;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb68);
                          if (*(ushort *)(param_1 + 0xb68) != 0) {
                            uVar28 = 0x18;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb6a);
                          if (*(ushort *)(param_1 + 0xb6a) != 0) {
                            uVar28 = 0x19;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb6c);
                          if (*(ushort *)(param_1 + 0xb6c) != 0) {
                            uVar28 = 0x1a;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb6e);
                          if (*(ushort *)(param_1 + 0xb6e) != 0) {
                            uVar28 = 0x1b;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb70);
                          if (*(ushort *)(param_1 + 0xb70) != 0) {
                            uVar28 = 0x1c;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb72);
                          if (*(ushort *)(param_1 + 0xb72) != 0) {
                            uVar28 = 0x1d;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb74);
                          if (*(ushort *)(param_1 + 0xb74) != 0) {
                            uVar28 = 0x1e;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb76);
                          if (*(ushort *)(param_1 + 0xb76) != 0) {
                            uVar28 = 0x1f;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb78);
                          if (*(ushort *)(param_1 + 0xb78) != 0) {
                            uVar28 = 0x20;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb7a);
                          if (*(ushort *)(param_1 + 0xb7a) != 0) {
                            uVar28 = 0x21;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb7c);
                          if (*(ushort *)(param_1 + 0xb7c) != 0) {
                            uVar28 = 0x22;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb7e);
                          if (*(ushort *)(param_1 + 0xb7e) != 0) {
                            uVar28 = 0x23;
                            goto LAB_02097927;
                          }
                          param_4 = (ulong)*(ushort *)(param_1 + 0xb80);
                          if (*(ushort *)(param_1 + 0xb80) != 0) {
                            uVar28 = 0x24;
                            goto LAB_02097927;
                          }
                          sVar22 = *(short *)(param_1 + 0xb82);
                          if (sVar22 == 0) {
                            sVar22 = *(short *)(param_1 + 0xb84);
                            if (sVar22 == 0) {
                              sVar22 = *(short *)(param_1 + 0xb86);
                              if (sVar22 == 0) {
                                uVar28 = 0x28;
                                auVar48 = (*(code *)PTR_DAT_0415a238)(0x28,0x28,&UNK_04018530);
                                param_3 = auVar48._8_8_;
                                uVar32 = auVar48._0_8_;
                                goto code_r0x02096e70;
                              }
                              uVar32 = 0x2a;
                            }
                            else {
                              uVar32 = 0x29;
                            }
                          }
                          else {
                            uVar32 = 0x28;
                          }
                          if (sVar22 == 3) {
                            uVar32 = (*(code *)PTR_DAT_0415a238)(uVar32,0x28,&UNK_04018548);
                            if (unaff_RBP != 0) {
                              (*(code *)PTR_DAT_0415a198)(unaff_R14);
                            }
                            if (puStack_a0 != (undefined *)0x0) {
                              (*(code *)PTR_DAT_0415a198)(puStack_98);
                            }
                            func_0x03fdfb90(uVar32);
                            pcVar4 = (code *)swi(3);
                            auVar48 = (*pcVar4)();
                            return auVar48;
                          }
                          goto LAB_020975ee;
                        }
                        uVar28 = 10;
                      }
                      else {
                        uVar28 = 9;
                      }
                    }
                    else {
                      uVar28 = 8;
                    }
                  }
                  else {
                    uVar28 = 7;
                  }
                }
                else {
                  uVar28 = 6;
                }
              }
              else {
                uVar28 = 5;
              }
            }
            else {
              uVar28 = 4;
            }
          }
          else {
            uVar28 = 2;
          }
        }
        else {
          uVar28 = 1;
        }
        iVar24 = (int)param_4;
        while (iVar24 == 3) {
LAB_02096fea:
          if (0x3e < *(ulong *)(lStack_d8 + 0x948)) {
            lStack_80 = lStack_d8 + 0xb20;
            lVar27 = lStack_d8 + 0xb38;
            cVar21 = *(char *)(*(long *)(lStack_d8 + 0x940) + 0x3e);
            if ((cVar21 == '\0') || (cVar21 == 'J')) {
              uVar28 = uVar28 + 2;
              uVar29 = 0;
              uVar34 = uVar28;
              goto LAB_02097040;
            }
            uVar34 = (ulong)(uint)((int)uVar28 * 2);
            uVar23 = *(ushort *)(lStack_d8 + 0xb3e + uVar34);
            puStack_a0 = (undefined *)0x0;
            puStack_98 = (ulong *)0x1;
            uStack_90 = 0;
            if (uVar23 == 0) goto LAB_0209725e;
            auStack_68._0_8_ = uVar28 * 2 + -0x48;
            puStack_88 = (ulong *)0x1;
            uVar28 = 0;
            uVar38 = 0;
            goto LAB_0209719f;
          }
          (*(code *)PTR_DAT_0415a238)(0x3e,*(ulong *)(lStack_d8 + 0x948),&UNK_04018560);
code_r0x020978b2:
          uVar28 = 0x14;
LAB_02097927:
          iVar24 = (int)param_4;
        }
      }
      else if (*(short *)(param_1 + 0xb38) == 3) {
        uVar28 = 0;
        goto LAB_02096fea;
      }
LAB_020975ee:
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f849,0x51,&UNK_040185d8);
      puVar26 = (undefined8 *)PTR_DAT_0415c598;
      lVar27 = extraout_RDX;
      goto LAB_0209760e;
    }
    goto code_r0x02097706;
  case '\f':
code_r0x02096e70:
    if (param_4 < 7) goto LAB_02097712;
    cVar21 = func_0x0212bde0(param_3 + 3,4);
    uStack_c8 = (undefined **)CONCAT71(uStack_c8._1_7_,cVar21);
    (*(code *)PTR_memcpy_0415a260)(param_5,&uStack_c8,param_6 != (ulong *)0x0);
    if (cVar21 == 'N') {
      *(undefined1 *)(param_1 + 0xb88) = 1;
      *(undefined1 *)(param_1 + 0xb8c) = 2;
      *(long *)(param_1 + 0x49a78) = *(long *)(param_1 + 0x48db0) * 2 + *(long *)(param_1 + 0x4a920)
      ;
      *(undefined1 *)(param_1 + 0x49a80) = 1;
code_r0x02096f88:
      func_0x01ec0150(param_1);
    }
    else {
      if (cVar21 == -0x11) {
        *(undefined1 *)(param_1 + 0xb88) = 0;
        *(undefined1 *)(param_1 + 0x49a80) = 0;
        goto code_r0x02096f88;
      }
      if (param_3[3] == '\x02') {
        *(undefined1 *)(param_1 + 0xb8c) = 0;
        uVar32 = *(undefined8 *)(param_1 + 0xb30);
        *(undefined8 *)(param_1 + 0xb30) = 0;
        func_0x0204d120(*(undefined8 *)(param_1 + 0xb28),uVar32);
        *(undefined1 *)(param_1 + 0xb89) = 0;
        break;
      }
    }
    *(undefined1 *)(param_1 + 0xb89) = 0;
    break;
  case '\r':
    if (param_4 < 3) goto LAB_02097712;
    if ((param_3[1] == '\0') && (param_3[2] == '\0')) {
      *(undefined1 *)(param_1 + 0xb88) = 0;
      *(undefined1 *)(param_1 + 0x49a80) = 0;
      func_0x01ec0150(param_1);
    }
    (*(code *)PTR_memset_0415a700)(param_5,0,param_6 != (ulong *)0x0);
    break;
  default:
    if (*param_3 != -1) goto LAB_02097712;
    *(undefined1 *)(param_1 + 0xb89) = 0;
    if (*(ulong *)(param_1 + 0x948) < 0x3f) {
      (*(code *)PTR_DAT_0415a238)(0x3e,*(ulong *)(param_1 + 0x948),&UNK_040185f0);
code_r0x02097896:
      uVar28 = 0x13;
      goto LAB_02097927;
    }
    cVar21 = *(char *)(*(long *)(param_1 + 0x940) + 0x3e);
    *(bool *)(param_1 + 0xb8a) = cVar21 != 'J' && cVar21 != '\0';
    *(undefined2 *)(param_1 + 0xb8b) = 0x100;
    *(undefined8 *)(param_1 + 0xb38) = 0;
    *(undefined8 *)(param_1 + 0xb40) = 0;
    *(undefined8 *)(param_1 + 0xb48) = 0;
    *(undefined8 *)(param_1 + 0xb50) = 0;
    *(undefined8 *)(param_1 + 0xb58) = 0;
    *(undefined8 *)(param_1 + 0xb60) = 0;
    *(undefined8 *)(param_1 + 0xb68) = 0;
    *(undefined8 *)(param_1 + 0xb70) = 0;
    *(undefined8 *)(param_1 + 0xb68) = 0;
    *(undefined8 *)(param_1 + 0xb70) = 0;
    *(undefined8 *)(param_1 + 0xb78) = 0;
    *(undefined8 *)(param_1 + 0xb80) = 0;
    if (((*(char *)(param_1 + 0xb88) == '\x01') && (cVar21 != '\0')) && (cVar21 != 'J')) {
      *(undefined2 *)(param_1 + 0xb89) = 0x500;
    }
    uStack_c8 = (undefined **)CONCAT53(uStack_c8._3_5_,0x100);
LAB_02096f35:
    puVar25 = (ulong *)0x3;
    if (param_6 < (ulong *)0x3) {
      puVar25 = param_6;
    }
    (*(code *)PTR_memcpy_0415a260)(param_5,&uStack_c8,puVar25);
  }
LAB_0209770e:
  uVar28 = 0;
  uVar32 = 0;
LAB_02097712:
  auVar49._8_8_ = uVar28 & 0xffffffff;
  auVar49._0_8_ = uVar32;
  return auVar49;
  while( true ) {
    uVar29 = uVar29 + 1;
    uVar34 = (ushort)uVar29 + uVar28;
    if (0x27 < uVar34) break;
LAB_02097040:
    if (*(short *)(lVar27 + uVar34 * 2) == 0) goto LAB_02097069;
  }
  uVar28 = (*(code *)PTR_DAT_0415a238)(uVar34,0x28,&UNK_04018578);
LAB_02097069:
  puStack_a0 = (undefined *)0x0;
  puStack_98 = (ulong *)0x1;
  uStack_90 = 0;
  if ((short)uVar29 == 0) {
    param_4 = 0;
    puVar25 = (ulong *)0x1;
    puVar33 = PTR_DAT_0415c5a8;
    param_6 = (ulong *)0x1;
  }
  else {
    puVar25 = (ulong *)0x1;
    uVar38 = 0;
    uVar34 = uStack_90;
    do {
      uStack_90 = uVar34;
      uVar2 = *(undefined2 *)(uVar28 * 2 + lVar27 + uVar38 * 2);
      if ((long)puStack_a0 - uStack_90 < 2) {
        func_0x02004500(&puStack_a0,uStack_90,2,1,1);
        puVar25 = puStack_98;
      }
      *(ushort *)((long)puVar25 + uStack_90) = CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8));
      param_4 = uStack_90 + 2;
      uVar38 = uVar38 + 1;
      uVar34 = param_4;
    } while ((uVar29 & 0xffff) != uVar38);
    puVar25 = puStack_98;
    puVar33 = PTR_DAT_0415c5a8;
    param_6 = puStack_98;
    if (param_4 < 3) {
      bVar40 = uStack_90 == 0;
      uStack_90 = param_4;
      if (bVar40) {
LAB_020972e8:
        lVar27 = 2;
        puVar26 = (undefined8 *)PTR_DAT_0415c5a0;
        uStack_90 = param_4;
        if (((short)*puStack_98 == -0x101) ||
           (puVar26 = (undefined8 *)PTR_DAT_0415c598, (short)*puStack_98 == -2)) goto LAB_0209760e;
      }
    }
    else {
      if (*(byte *)((long)puStack_98 + 2) != 0xbf || (short)*puStack_98 != -0x4411)
      goto LAB_020972e8;
      lVar27 = 3;
      puVar26 = (undefined8 *)PTR_DAT_0415c590;
      uStack_90 = param_4;
LAB_0209760e:
      param_4 = param_4 - lVar27;
      puVar25 = (ulong *)(lVar27 + (long)param_6);
      puVar33 = (undefined *)*puVar26;
    }
  }
  (*(code *)PTR_DAT_0415c530)(&uStack_c8,puVar33,puVar25,param_4);
  puVar33 = uStack_c0;
  ppuVar18 = uStack_c8;
  if (auStack_b8[8] != '\0') {
    uStack_c0 = &UNK_02300fc0;
    uStack_c8 = unaff_R14;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f823,&uStack_c8,&UNK_04018590);
    goto LAB_0209786e;
  }
  if ((long)auStack_b8._0_8_ < 0) {
    uVar32 = 0;
LAB_02097648:
    (*(code *)PTR_DAT_0415a1e8)(uVar32,auStack_b8._0_8_);
    goto LAB_0209786e;
  }
  if (auStack_b8._0_8_ == 0) {
    lVar27 = 1;
  }
  else {
    uVar32 = 1;
    lVar27 = (*(code *)PTR_DAT_0415a1f8)(auStack_b8._0_8_,1);
    if (lVar27 == 0) goto LAB_02097648;
    (*(code *)PTR_memcpy_0415a260)(lVar27,puVar33,auStack_b8._0_8_);
  }
  lVar39 = *(long *)(lStack_d8 + 0xb30);
  if (lVar39 == *(long *)(lStack_d8 + 0xb20)) {
    (*(code *)PTR_DAT_0415b188)(lStack_80);
  }
  lVar3 = *(long *)(lStack_d8 + 0xb28);
  *(undefined8 *)(lVar3 + lVar39 * 0x18) = auStack_b8._0_8_;
  *(long *)(lVar3 + 8 + lVar39 * 0x18) = lVar27;
  *(undefined8 *)(lVar3 + 0x10 + lVar39 * 0x18) = auStack_b8._0_8_;
  *(long *)(lStack_d8 + 0xb30) = lVar39 + 1;
  if ((long)ppuVar18 - 1U < 0xfffffffffffffffe) {
    (*(code *)PTR_DAT_0415a198)(puVar33);
  }
  if (puStack_a0 != (undefined *)0x0) {
    (*(code *)PTR_DAT_0415a198)(param_6);
  }
LAB_020976fe:
  *(undefined1 *)(lStack_d8 + 0xb8b) = 0;
code_r0x02097706:
  *(undefined1 *)(lStack_d8 + 0xb89) = 1;
  goto LAB_0209770e;
LAB_0209719f:
  do {
    if (auStack_68._0_8_ + uVar38 == 0) {
      (*(code *)PTR_DAT_0415a238)(0x28,0x28,&UNK_040185c0);
      goto LAB_0209786e;
    }
    puStack_78 = (undefined *)(uVar38 + lVar27 + uVar34 + 8);
    puStack_70 = PTR_DAT_0415c3f8;
    (*(code *)PTR_DAT_0415a4f8)(&uStack_c8,&UNK_003f1778,&puStack_78);
    puVar33 = uStack_c0;
    ppuVar18 = uStack_c8;
    uVar32 = auStack_b8._0_8_;
    if ((long)puStack_a0 - uVar28 < (ulong)auStack_b8._0_8_) {
      func_0x02004500(&puStack_a0,uVar28,auStack_b8._0_8_,1,1);
      puStack_88 = puStack_98;
      uVar28 = uStack_90;
LAB_020971fa:
      (*(code *)PTR_memcpy_0415a260)((byte *)(uVar28 + (long)puStack_88),puVar33,uVar32);
      uVar28 = uStack_90;
    }
    else if (auStack_b8._0_8_ != 0) goto LAB_020971fa;
    uVar28 = uVar28 + uVar32;
    uStack_90 = uVar28;
    if (ppuVar18 != (undefined **)0x0) {
      (*(code *)PTR_DAT_0415a198)(puVar33);
    }
    uVar38 = uVar38 + 2;
  } while ((uint)uVar23 * 2 != uVar38);
LAB_0209725e:
  auVar48 = in_ZMM2._0_16_;
  if (_DAT_0416d7a0 != 0) {
    puStack_78 = &DAT_0416d780;
    uStack_c8 = &puStack_78;
    (*(code *)PTR_DAT_0415a210)(&DAT_0416d7a0,1,&uStack_c8,&UNK_040181a8,&UNK_040181d0);
    auVar48 = in_ZMM2._0_16_;
  }
  uVar28 = uStack_90;
  puVar19 = puStack_98;
  lVar27 = _DAT_0416d780;
  puVar33 = PTR_bcmp_0415a280;
  puVar25 = puStack_88;
  if (_DAT_0416d798 != 0) {
    uVar38 = 0x243f6a8885a308d3;
    uVar34 = 0x13198a2e03707344;
    if (uStack_90 < 0x11) {
      if (7 < uStack_90) {
        uVar38 = *puStack_98 ^ 0x243f6a8885a308d3;
        goto LAB_020973f8;
      }
      if (uStack_90 < 4) {
        if (uStack_90 != 0) {
          uVar38 = (ulong)(byte)*puStack_98 ^ 0x243f6a8885a308d3;
          uVar34 = (ulong)CONCAT11(*(byte *)((long)puStack_98 + (uStack_90 - 1)),
                                   *(byte *)((long)puStack_98 + (uStack_90 >> 1))) ^
                   0x13198a2e03707344;
        }
      }
      else {
        uVar38 = (ulong)(uint)*puStack_98 ^ 0x243f6a8885a308d3;
        uVar34 = (ulong)*(uint *)((long)puStack_98 + (uStack_90 - 4)) ^ 0x13198a2e03707344;
      }
    }
    else {
      uVar35 = (uStack_90 - 0x11 >> 4) + 1;
      puVar25 = puStack_98;
      if (uStack_90 - 0x11 < 0x30) {
LAB_020973bc:
        uVar37 = 0;
        uVar36 = uVar38;
        do {
          uVar38 = uVar34;
          auVar10._8_8_ = 0;
          auVar10._0_8_ = *(ulong *)((long)puVar25 + uVar37 + 8) ^ 0xa4093822299f31d0;
          auVar16._8_8_ = 0;
          auVar16._0_8_ = uVar36 ^ *(ulong *)((long)puVar25 + uVar37);
          uVar34 = SUB168(auVar10 * auVar16,8) ^ SUB168(auVar10 * auVar16,0);
          uVar37 = uVar37 + 0x10;
          uVar36 = uVar38;
        } while (((uint)uVar35 & 3) << 4 != uVar37);
      }
      else {
        uVar36 = uVar35 & 0xfffffffffffffffc;
        do {
          auVar7._8_8_ = 0;
          auVar7._0_8_ = puVar25[1] ^ 0xa4093822299f31d0;
          auVar12._8_8_ = 0;
          auVar12._0_8_ = uVar38 ^ *puVar25;
          auVar45._8_8_ = 0;
          auVar45._0_8_ = puVar25[3] ^ 0xa4093822299f31d0;
          auVar13._8_8_ = 0;
          auVar13._0_8_ = uVar34 ^ puVar25[2];
          auVar8._8_8_ = 0;
          auVar8._0_8_ = puVar25[5] ^ 0xa4093822299f31d0;
          auVar14._8_8_ = 0;
          auVar14._0_8_ = SUB168(auVar7 * auVar12,8) ^ SUB168(auVar7 * auVar12,0) ^ puVar25[4];
          auVar9._8_8_ = 0;
          auVar9._0_8_ = puVar25[7] ^ 0xa4093822299f31d0;
          auVar15._8_8_ = 0;
          auVar15._0_8_ = SUB168(auVar45 * auVar13,8) ^ SUB168(auVar45 * auVar13,0) ^ puVar25[6];
          uVar38 = SUB168(auVar8 * auVar14,8) ^ SUB168(auVar8 * auVar14,0);
          puVar25 = puVar25 + 8;
          uVar34 = SUB168(auVar9 * auVar15,8) ^ SUB168(auVar9 * auVar15,0);
          uVar36 = uVar36 - 4;
        } while (uVar36 != 0);
        if ((uVar35 & 3) != 0) goto LAB_020973bc;
      }
      uVar38 = uVar38 ^ *(ulong *)((long)puStack_98 + (uStack_90 - 0x10));
LAB_020973f8:
      uVar34 = uVar34 ^ *(ulong *)((long)puStack_98 + (uStack_90 - 8));
    }
    auVar11._8_8_ = 0;
    auVar11._0_8_ = uVar38;
    auVar17._8_8_ = 0;
    auVar17._0_8_ = uVar34;
    uVar38 = (SUB168(auVar11 * auVar17,0) ^ uStack_90 ^ SUB168(auVar11 * auVar17,8)) *
             0x1427bb2d3769b199 + 0x44456f4434471b3b;
    uVar34 = uVar38 * 0x4000000;
    pbVar31 = (byte *)(uVar38 >> 0x26 | uVar34);
    bVar41 = (byte)(uVar34 >> 0x39);
    auVar44 = ZEXT1664(CONCAT115(bVar41,CONCAT114(bVar41,CONCAT113(bVar41,CONCAT112(bVar41,CONCAT111
                                                  (bVar41,CONCAT110(bVar41,CONCAT19(bVar41,CONCAT18(
                                                  bVar41,CONCAT17(bVar41,CONCAT16(bVar41,CONCAT15(
                                                  bVar41,CONCAT14(bVar41,CONCAT13(bVar41,CONCAT12(
                                                  bVar41,CONCAT11(bVar41,bVar41))))))))))))))));
    puVar30 = (ulong *)0x0;
    auVar48 = vpcmpeqd_avx(auVar48,auVar48);
    auVar46 = ZEXT1664(auVar48);
    uVar34 = _DAT_0416d788;
    while( true ) {
      uVar38 = (ulong)pbVar31 & uVar34;
      auVar48 = vpcmpeqb_avx(*(undefined1 (*) [16])(lVar27 + uVar38),auVar44._0_16_);
      uVar23 = (ushort)(SUB161(auVar48 >> 7,0) & 1) | (ushort)(SUB161(auVar48 >> 0xf,0) & 1) << 1 |
               (ushort)(SUB161(auVar48 >> 0x17,0) & 1) << 2 |
               (ushort)(SUB161(auVar48 >> 0x1f,0) & 1) << 3 |
               (ushort)(SUB161(auVar48 >> 0x27,0) & 1) << 4 |
               (ushort)(SUB161(auVar48 >> 0x2f,0) & 1) << 5 |
               (ushort)(SUB161(auVar48 >> 0x37,0) & 1) << 6 |
               (ushort)(SUB161(auVar48 >> 0x3f,0) & 1) << 7 |
               (ushort)(SUB161(auVar48 >> 0x47,0) & 1) << 8 |
               (ushort)(SUB161(auVar48 >> 0x4f,0) & 1) << 9 |
               (ushort)(SUB161(auVar48 >> 0x57,0) & 1) << 10 |
               (ushort)(SUB161(auVar48 >> 0x5f,0) & 1) << 0xb |
               (ushort)(SUB161(auVar48 >> 0x67,0) & 1) << 0xc |
               (ushort)(SUB161(auVar48 >> 0x6f,0) & 1) << 0xd |
               (ushort)(SUB161(auVar48 >> 0x77,0) & 1) << 0xe |
               (ushort)(byte)(auVar48[0xf] >> 7) << 0xf;
      uVar29 = (uint)uVar23;
      auVar45 = *(undefined1 (*) [16])(lVar27 + uVar38);
      auVar8 = auVar44._0_16_;
      puVar25 = puStack_88;
      auVar48 = auStack_68;
      auVar7 = auStack_48;
      while (puStack_88 = puVar30, auStack_68 = auVar8, auStack_48 = auVar45,
            auVar45 = auVar46._0_16_, uVar23 != 0) {
        uVar5 = 0;
        for (uVar6 = uVar29; (uVar6 & 1) == 0; uVar6 = uVar6 >> 1 | 0x80000000) {
          uVar5 = uVar5 + 1;
        }
        lVar39 = (uVar5 + uVar38 & uVar34) * -0x30;
        uStack_50 = uVar34;
        if (uVar28 == *(ulong *)(lVar27 + -0x20 + lVar39)) {
          lVar39 = lVar39 + lVar27;
          iVar24 = (*(code *)puVar33)(puVar19,*(undefined8 *)(lVar39 + -0x28),uVar28);
          auVar45 = auVar46._0_16_;
          if (iVar24 == 0) {
            (*(code *)PTR_DAT_0415aa60)(&uStack_c8,lVar39 + -0x18);
            lVar27 = *(long *)(lStack_d8 + 0xb30);
            if (lVar27 == *(long *)(lStack_d8 + 0xb20)) {
              (*(code *)PTR_DAT_0415b188)(lStack_80);
            }
            lVar39 = *(long *)(lStack_d8 + 0xb28);
            *(undefined8 *)(lVar39 + 0x10 + lVar27 * 0x18) = auStack_b8._0_8_;
            plVar1 = (long *)(lVar39 + lVar27 * 0x18);
            *plVar1 = (long)uStack_c8;
            plVar1[1] = (long)uStack_c0;
            *(long *)(lStack_d8 + 0xb30) = lVar27 + 1;
            if (puStack_a0 != (undefined *)0x0) {
              (*(code *)PTR_DAT_0415a198)(puVar19);
            }
            goto LAB_020976fe;
          }
        }
        uVar23 = (ushort)(uVar29 - 1) & (ushort)uVar29;
        uVar29 = CONCAT22((short)(uVar29 - 1 >> 0x10),uVar23);
        auVar44 = ZEXT1664(auStack_68);
        auVar48 = vpcmpeqd_avx(auVar45,auVar45);
        auVar46 = ZEXT1664(auVar48);
        auVar45 = auStack_48;
        auVar8 = auStack_68;
        puVar30 = puStack_88;
        uVar34 = uStack_50;
        puVar25 = puStack_88;
        auVar48 = auStack_68;
        auVar7 = auStack_48;
      }
      auVar45 = vpcmpeqb_avx(auStack_48,auVar45);
      auStack_68 = auVar48;
      auStack_48 = auVar7;
      if ((((((((((((((((SUB161(auVar45 >> 7,0) & 1) != 0 || (SUB161(auVar45 >> 0xf,0) & 1) != 0) ||
                      (SUB161(auVar45 >> 0x17,0) & 1) != 0) || (SUB161(auVar45 >> 0x1f,0) & 1) != 0)
                    || (SUB161(auVar45 >> 0x27,0) & 1) != 0) || (SUB161(auVar45 >> 0x2f,0) & 1) != 0
                   ) || (SUB161(auVar45 >> 0x37,0) & 1) != 0) ||
                 (SUB161(auVar45 >> 0x3f,0) & 1) != 0) || (SUB161(auVar45 >> 0x47,0) & 1) != 0) ||
               (SUB161(auVar45 >> 0x4f,0) & 1) != 0) || (SUB161(auVar45 >> 0x57,0) & 1) != 0) ||
             (SUB161(auVar45 >> 0x5f,0) & 1) != 0) || (SUB161(auVar45 >> 0x67,0) & 1) != 0) ||
           (SUB161(auVar45 >> 0x6f,0) & 1) != 0) || (SUB161(auVar45 >> 0x77,0) & 1) != 0) ||
          auVar45[0xf] < '\0') break;
      pbVar31 = (byte *)((long)puStack_88 + uVar38 + 0x10);
      puVar30 = puStack_88 + 2;
      puStack_88 = puVar25;
    }
  }
  puStack_88 = puVar25;
  uStack_c8 = &puStack_a0;
  uStack_c0 = &UNK_0209c460;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_00389ed9,&uStack_c8,&UNK_040185a8);
LAB_0209786e:
                    /* WARNING: Does not return */
  pcVar4 = (code *)invalidInstructionException();
  (*pcVar4)();
}

