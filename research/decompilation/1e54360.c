
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01f54360(long param_1,undefined8 param_2,long *param_3)

{
  undefined4 uVar1;
  undefined1 (*pauVar2) [32];
  ulong uVar3;
  code *pcVar4;
  undefined1 auVar5 [32];
  byte bVar6;
  undefined1 uVar7;
  long lVar8;
  long *plVar9;
  undefined2 *puVar10;
  long lVar11;
  ulong *puVar12;
  ulong extraout_RDX;
  ulong uVar13;
  uint uVar14;
  ulong uVar15;
  undefined8 uVar16;
  ulong *puVar17;
  long lStack_48;
  undefined1 (*pauStack_40) [32];
  long lStack_38;
  undefined1 (*pauStack_30) [32];
  long lStack_28;
  
  *(undefined4 *)(param_1 + 0x9d4) = 1;
  if (param_3 == (long *)0x0) {
    lVar8 = 1;
    lVar11 = *(long *)(param_1 + 0x938);
  }
  else {
    lVar8 = (*(code *)PTR_DAT_0415a1f8)(param_3,1);
    if (lVar8 == 0) {
      uVar16 = (*(code *)PTR_DAT_0415a1e8)(1,param_3);
      if (lStack_48 != 0) {
        (*(code *)PTR_DAT_0415a198)(pauStack_40);
      }
      func_0x03fdfb90(uVar16);
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    (*(code *)PTR_memcpy_0415a260)(lVar8,param_2,param_3);
    lVar11 = *(long *)(param_1 + 0x938);
  }
  if (lVar11 != 0) {
    (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x940));
  }
  *(long **)(param_1 + 0x938) = param_3;
  *(long *)(param_1 + 0x940) = lVar8;
  *(long **)(param_1 + 0x948) = param_3;
  plVar9 = param_3;
  if ((long *)0x3e < param_3) {
    bVar6 = *(char *)(lVar8 + 0x3e) + 0xbc;
    if (bVar6 < 0x16) {
      uVar7 = (&UNK_00b446ac)[bVar6];
    }
    else {
      uVar7 = 0;
    }
    *(undefined1 *)(param_1 + 0xa2e) = uVar7;
    if (param_3 < (long *)0x1000) {
      (*(code *)PTR_DAT_0415a1e0)(0x40,0x1000,param_3,&UNK_0400d278);
    }
    else {
      (*(code *)PTR_DAT_0415f7c0)(&lStack_48,lVar8 + 0x40,0xfc0);
      if (((lStack_38 == 0x40) &&
          (auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_00344aa0,pauStack_40[1] ^ _DAT_00343180),
          auVar5 != (undefined1  [32])0x0)) &&
         (auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_0033b540,pauStack_40[1] ^ _DAT_0033d620),
         auVar5 != (undefined1  [32])0x0)) {
        auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_00343d40,pauStack_40[1] ^ _DAT_003431a0);
        if (auVar5 == (undefined1  [32])0x0) {
          *(undefined1 *)(param_1 + 0xa2f) = 0x78;
        }
        else {
          auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_00342320,pauStack_40[1] ^ _DAT_0033ac60);
          if (auVar5 == (undefined1  [32])0x0) {
            *(undefined1 *)(param_1 + 0xa2f) = 0x91;
          }
          else {
            auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_00342360,pauStack_40[1] ^ _DAT_00342340);
            if (auVar5 == (undefined1  [32])0x0) {
              *(undefined1 *)(param_1 + 0xa2f) = 0x85;
            }
            else {
              auVar5 = vpor_avx2(*pauStack_40 ^ _DAT_0033e880,pauStack_40[1] ^ _DAT_00341dc0);
              if (auVar5 != (undefined1  [32])0x0) goto LAB_01f54529;
              *(undefined1 *)(param_1 + 0xa2f) = 0xdd;
              *(undefined4 *)(param_1 + 0x9d8) = 1;
            }
          }
        }
      }
      else {
LAB_01f54529:
        *(undefined1 *)(param_1 + 0xa2f) = 0x3f;
      }
      if (lStack_48 != 0) {
        (*(code *)PTR_DAT_0415a198)();
      }
      (*(code *)PTR_DAT_0415f7c0)(&lStack_48,lVar8,param_3);
      if (*(long *)(param_1 + 0x4b218) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x4b220));
      }
      *(long *)(param_1 + 0x4b228) = lStack_38;
      *(long *)(param_1 + 0x4b218) = lStack_48;
      *(undefined1 (**) [32])(param_1 + 0x4b220) = pauStack_40;
      plVar9 = (long *)(*(code *)PTR_DAT_0415a1f8)(3,1);
      param_3 = (long *)(param_1 + 0x4b218);
      if (plVar9 != (long *)0x0) {
        *(char *)((long)plVar9 + 2) = *(char *)(lVar8 + 0x3d);
        *(undefined2 *)plVar9 = *(undefined2 *)(lVar8 + 0x3b);
        (*(code *)PTR_DAT_0415aa20)(&lStack_48,plVar9,3);
        if ((int)lStack_48 == 1) goto LAB_01f54704;
        if (*(long *)(param_1 + 0x4b200) != 0) {
          (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x4b208));
        }
        *(undefined8 *)(param_1 + 0x4b200) = 3;
        *(long **)(param_1 + 0x4b208) = plVar9;
        *(undefined8 *)(param_1 + 0x4b210) = 3;
        if ((((char)*plVar9 == '\0') || (*(char *)((long)plVar9 + 1) == '\0')) ||
           (*(char *)((long)plVar9 + 2) == '\0')) {
          puVar10 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(3,1);
          param_3 = plVar9;
          if (puVar10 == (undefined2 *)0x0) goto LAB_01f546df;
          *(undefined1 *)(puVar10 + 1) = 0x4b;
          *puVar10 = 0x4e55;
          (*(code *)PTR_DAT_0415a198)(plVar9);
          *(undefined8 *)(param_1 + 0x4b200) = 3;
          *(undefined2 **)(param_1 + 0x4b208) = puVar10;
          *(undefined8 *)(param_1 + 0x4b210) = 3;
        }
        if (*(long *)(param_1 + 0x4b228) != 0x40) {
          return;
        }
        pauVar2 = *(undefined1 (**) [32])(param_1 + 0x4b220);
        auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00342420,pauVar2[1] ^ _UNK_00344b40);
        lVar11 = 0x10;
        if (auVar5 == (undefined1  [32])0x0) {
          puVar12 = (ulong *)&UNK_0032ae90;
          uVar16 = 0x952c38315a5ac4d4;
        }
        else {
          auVar5 = vpor_avx2(*pauVar2 ^ _UNK_003437e0,pauVar2[1] ^ _UNK_003418a0);
          puVar12 = (ulong *)&UNK_0032f140;
          if (auVar5 == (undefined1  [32])0x0) {
            uVar16 = 0x424ff9d667973ce4;
          }
          else {
            auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033f2a0,pauVar2[1] ^ _UNK_0033d6e0);
            if (auVar5 == (undefined1  [32])0x0) {
              uVar16 = 0x2375528cf5881e4f;
            }
            else {
              auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00344280,pauVar2[1] ^ _UNK_0033ee60);
              if (auVar5 == (undefined1  [32])0x0) {
                puVar12 = (ulong *)&UNK_00340940;
                uVar16 = 0x26faf2b54dff7c8c;
                lVar11 = 0x20;
              }
              else {
                auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00342440,pauVar2[1] ^ _UNK_00345060);
                if (auVar5 == (undefined1  [32])0x0) {
                  puVar12 = (ulong *)&UNK_00c89630;
                  lVar11 = 0xe0;
                  uVar16 = 0xbcf37e9c366c9b22;
                }
                else {
                  auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033bac0,pauVar2[1] ^ _UNK_003401c0);
                  if (auVar5 == (undefined1  [32])0x0) {
                    puVar12 = (ulong *)&UNK_0033d240;
                    uVar16 = 0x610b7e59cf8d90ce;
                    lVar11 = 0x20;
                  }
                  else {
                    auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033f820,pauVar2[1] ^ _UNK_00342460);
                    if (auVar5 == (undefined1  [32])0x0) {
                      puVar12 = (ulong *)&UNK_00c89530;
                      uVar16 = 0xe0c4e5ebd535741b;
                      lVar11 = 0x100;
                    }
                    else {
                      auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033e320,pauVar2[1] ^ _UNK_00342840);
                      if (auVar5 == (undefined1  [32])0x0) {
                        puVar12 = (ulong *)&UNK_00c89430;
                        uVar16 = 0xd524cbacf90df38a;
                        lVar11 = 0x100;
                      }
                      else {
                        auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00342860,pauVar2[1] ^ _UNK_00345080);
                        if (auVar5 == (undefined1  [32])0x0) {
                          puVar12 = (ulong *)&UNK_00c89310;
                          uVar16 = 0x324e05b59bf6c494;
                          lVar11 = 0x120;
                        }
                        else {
                          auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00343800,pauVar2[1] ^ _UNK_003442a0);
                          if (auVar5 == (undefined1  [32])0x0) {
                            puVar12 = (ulong *)&UNK_00c891f0;
                            uVar16 = 0x88c326cfecd15dd3;
                            lVar11 = 0x120;
                          }
                          else {
                            auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00341e80,pauVar2[1] ^ _UNK_00342da0);
                            if (auVar5 == (undefined1  [32])0x0) {
                              puVar12 = (ulong *)&UNK_0032ba60;
                              uVar16 = 0x796c25e18c729f25;
                            }
                            else {
                              auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00341ea0,pauVar2[1] ^ _UNK_0033b140
                                                );
                              if (auVar5 == (undefined1  [32])0x0) {
                                puVar12 = (ulong *)&UNK_003316c0;
                                uVar16 = 0x4142a872c1894420;
                              }
                              else {
                                auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033cc40,
                                                   pauVar2[1] ^ _UNK_003418c0);
                                if (auVar5 == (undefined1  [32])0x0) {
                                  puVar12 = (ulong *)&UNK_003401e0;
                                  uVar16 = 0x49005cf7dfb831d4;
                                  lVar11 = 0x20;
                                }
                                else {
                                  auVar5 = vpor_avx2(*pauVar2 ^ _UNK_003446c0,
                                                     pauVar2[1] ^ _UNK_00341ec0);
                                  if (auVar5 == (undefined1  [32])0x0) {
                                    puVar12 = (ulong *)&UNK_00343240;
                                    uVar16 = 0xc2b565f65efbb07c;
                                    lVar11 = 0x20;
                                  }
                                  else {
                                    auVar5 = vpor_avx2(*pauVar2 ^ _UNK_00343820,
                                                       pauVar2[1] ^ _UNK_00342480);
                                    if (auVar5 == (undefined1  [32])0x0) {
                                      puVar12 = (ulong *)&UNK_00c89160;
                                      lVar11 = 0x90;
                                      uVar16 = 0x997f08e2747c994a;
                                    }
                                    else {
                                      auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033dce0,
                                                         pauVar2[1] ^ _UNK_00343840);
                                      lVar11 = 0xc0;
                                      if (auVar5 == (undefined1  [32])0x0) {
                                        puVar12 = (ulong *)&UNK_00c890a0;
                                        uVar16 = 0x22cf46e14210592b;
                                      }
                                      else {
                                        auVar5 = vpor_avx2(*pauVar2 ^ _UNK_0033acc0,
                                                           pauVar2[1] ^ _UNK_0033c600);
                                        if (auVar5 != (undefined1  [32])0x0) {
                                          return;
                                        }
                                        puVar12 = (ulong *)&UNK_00c88fe0;
                                        uVar16 = 0x959498d4a42fa374;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        lVar8 = *(long *)(param_1 + 0x940);
        uVar13 = *(ulong *)(param_1 + 0x948);
        uVar14 = ((uint)(lVar11 - 0x10U >> 4) & 0xfffffff) + 1 & 3;
        uVar15 = (ulong)uVar14;
        puVar17 = puVar12;
        if (uVar14 != 0) {
          do {
            uVar3 = *puVar17;
            if ((0xfffffffffffffffb < uVar3) || (uVar13 < uVar3 + 4)) goto code_r0x020d4e28;
            uVar1 = (undefined4)puVar17[1];
            puVar17 = puVar17 + 2;
            *(uint *)(lVar8 + uVar3) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
            uVar15 = uVar15 - 1;
          } while (uVar15 != 0);
        }
        if (0x2f < (uint)(lVar11 - 0x10U)) {
          do {
            uVar15 = *puVar17;
            if ((0xfffffffffffffffb < uVar15) || (uVar13 < uVar15 + 4)) goto code_r0x020d4e28;
            uVar1 = (undefined4)puVar17[1];
            *(uint *)(lVar8 + uVar15) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
            uVar15 = puVar17[2];
            if ((0xfffffffffffffffb < uVar15) || (uVar13 < uVar15 + 4)) goto code_r0x020d4e28;
            uVar1 = (undefined4)puVar17[3];
            *(uint *)(lVar8 + uVar15) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
            uVar15 = puVar17[4];
            if ((0xfffffffffffffffb < uVar15) || (uVar13 < uVar15 + 4)) goto code_r0x020d4e28;
            uVar1 = (undefined4)puVar17[5];
            *(uint *)(lVar8 + uVar15) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
            uVar15 = puVar17[6];
            if ((0xfffffffffffffffb < uVar15) || (uVar13 < uVar15 + 4)) goto code_r0x020d4e28;
            uVar1 = (undefined4)puVar17[7];
            puVar17 = puVar17 + 8;
            *(uint *)(lVar8 + uVar15) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
          } while (puVar17 != (ulong *)((long)puVar12 + lVar11));
        }
        if (0x17 < uVar13) {
          *(undefined8 *)(lVar8 + 0x10) = uVar16;
          (*(code *)PTR_DAT_0415f3a8)(&UNK_00c89710,0x39);
          return;
        }
code_r0x020d4e38:
        (*(code *)PTR_DAT_0415a1e0)(0x10,0x18,uVar13,&UNK_0401a868);
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
    }
LAB_01f546df:
    (*(code *)PTR_DAT_0415a1e8)(1,3);
    plVar9 = param_3;
  }
  (*(code *)PTR_DAT_0415a238)(0x3e,plVar9,&UNK_0400d248);
LAB_01f54704:
  lStack_28 = lStack_38;
  lStack_48 = 3;
  lStack_38 = 3;
  pauStack_30 = pauStack_40;
  pauStack_40 = (undefined1 (*) [32])plVar9;
  (*(code *)PTR_DAT_0415a318)(&UNK_00b43f6f,0x2b,&lStack_48,&UNK_0400b9f8,&UNK_0400d260);
                    /* WARNING: Does not return */
  pcVar4 = (code *)invalidInstructionException();
  (*pcVar4)();
code_r0x020d4e28:
  (*(code *)PTR_DAT_0415a1e0)();
  uVar13 = extraout_RDX;
  goto code_r0x020d4e38;
}

