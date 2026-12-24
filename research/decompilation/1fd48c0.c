
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_020d48c0(long param_1)

{
  undefined4 uVar1;
  undefined1 (*pauVar2) [32];
  long lVar3;
  ulong uVar4;
  code *pcVar5;
  undefined1 auVar6 [32];
  long lVar7;
  ulong *puVar8;
  ulong extraout_RDX;
  ulong uVar9;
  uint uVar10;
  ulong uVar11;
  undefined8 uVar12;
  ulong *puVar13;
  
  if (*(long *)(param_1 + 0x4b228) != 0x40) {
    return;
  }
  pauVar2 = *(undefined1 (**) [32])(param_1 + 0x4b220);
  auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00342420,pauVar2[1] ^ _DAT_00344b40);
  lVar7 = 0x10;
  if (auVar6 == (undefined1  [32])0x0) {
    puVar8 = (ulong *)&UNK_0032ae90;
    uVar12 = 0x952c38315a5ac4d4;
  }
  else {
    auVar6 = vpor_avx2(*pauVar2 ^ _DAT_003437e0,pauVar2[1] ^ _DAT_003418a0);
    puVar8 = (ulong *)&UNK_0032f140;
    if (auVar6 == (undefined1  [32])0x0) {
      uVar12 = 0x424ff9d667973ce4;
    }
    else {
      auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033f2a0,pauVar2[1] ^ _DAT_0033d6e0);
      if (auVar6 == (undefined1  [32])0x0) {
        uVar12 = 0x2375528cf5881e4f;
      }
      else {
        auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00344280,pauVar2[1] ^ _DAT_0033ee60);
        if (auVar6 == (undefined1  [32])0x0) {
          puVar8 = (ulong *)&UNK_00340940;
          uVar12 = 0x26faf2b54dff7c8c;
          lVar7 = 0x20;
        }
        else {
          auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00342440,pauVar2[1] ^ _DAT_00345060);
          if (auVar6 == (undefined1  [32])0x0) {
            puVar8 = (ulong *)&UNK_00c89630;
            lVar7 = 0xe0;
            uVar12 = 0xbcf37e9c366c9b22;
          }
          else {
            auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033bac0,pauVar2[1] ^ _DAT_003401c0);
            if (auVar6 == (undefined1  [32])0x0) {
              puVar8 = (ulong *)&UNK_0033d240;
              uVar12 = 0x610b7e59cf8d90ce;
              lVar7 = 0x20;
            }
            else {
              auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033f820,pauVar2[1] ^ _DAT_00342460);
              if (auVar6 == (undefined1  [32])0x0) {
                puVar8 = (ulong *)&UNK_00c89530;
                uVar12 = 0xe0c4e5ebd535741b;
                lVar7 = 0x100;
              }
              else {
                auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033e320,pauVar2[1] ^ _DAT_00342840);
                if (auVar6 == (undefined1  [32])0x0) {
                  puVar8 = (ulong *)&UNK_00c89430;
                  uVar12 = 0xd524cbacf90df38a;
                  lVar7 = 0x100;
                }
                else {
                  auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00342860,pauVar2[1] ^ _DAT_00345080);
                  if (auVar6 == (undefined1  [32])0x0) {
                    puVar8 = (ulong *)&UNK_00c89310;
                    uVar12 = 0x324e05b59bf6c494;
                    lVar7 = 0x120;
                  }
                  else {
                    auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00343800,pauVar2[1] ^ _DAT_003442a0);
                    if (auVar6 == (undefined1  [32])0x0) {
                      puVar8 = (ulong *)&UNK_00c891f0;
                      uVar12 = 0x88c326cfecd15dd3;
                      lVar7 = 0x120;
                    }
                    else {
                      auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00341e80,pauVar2[1] ^ _DAT_00342da0);
                      if (auVar6 == (undefined1  [32])0x0) {
                        puVar8 = (ulong *)&UNK_0032ba60;
                        uVar12 = 0x796c25e18c729f25;
                      }
                      else {
                        auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00341ea0,pauVar2[1] ^ _DAT_0033b140);
                        if (auVar6 == (undefined1  [32])0x0) {
                          puVar8 = (ulong *)&UNK_003316c0;
                          uVar12 = 0x4142a872c1894420;
                        }
                        else {
                          auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033cc40,pauVar2[1] ^ _DAT_003418c0);
                          if (auVar6 == (undefined1  [32])0x0) {
                            puVar8 = (ulong *)&UNK_003401e0;
                            uVar12 = 0x49005cf7dfb831d4;
                            lVar7 = 0x20;
                          }
                          else {
                            auVar6 = vpor_avx2(*pauVar2 ^ _DAT_003446c0,pauVar2[1] ^ _DAT_00341ec0);
                            if (auVar6 == (undefined1  [32])0x0) {
                              puVar8 = (ulong *)&UNK_00343240;
                              uVar12 = 0xc2b565f65efbb07c;
                              lVar7 = 0x20;
                            }
                            else {
                              auVar6 = vpor_avx2(*pauVar2 ^ _DAT_00343820,pauVar2[1] ^ _DAT_00342480
                                                );
                              if (auVar6 == (undefined1  [32])0x0) {
                                puVar8 = (ulong *)&UNK_00c89160;
                                lVar7 = 0x90;
                                uVar12 = 0x997f08e2747c994a;
                              }
                              else {
                                auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033dce0,
                                                   pauVar2[1] ^ _DAT_00343840);
                                lVar7 = 0xc0;
                                if (auVar6 == (undefined1  [32])0x0) {
                                  puVar8 = (ulong *)&UNK_00c890a0;
                                  uVar12 = 0x22cf46e14210592b;
                                }
                                else {
                                  auVar6 = vpor_avx2(*pauVar2 ^ _DAT_0033acc0,
                                                     pauVar2[1] ^ _DAT_0033c600);
                                  if (auVar6 != (undefined1  [32])0x0) {
                                    return;
                                  }
                                  puVar8 = (ulong *)&UNK_00c88fe0;
                                  uVar12 = 0x959498d4a42fa374;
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
  lVar3 = *(long *)(param_1 + 0x940);
  uVar9 = *(ulong *)(param_1 + 0x948);
  uVar10 = ((uint)(lVar7 - 0x10U >> 4) & 0xfffffff) + 1 & 3;
  uVar11 = (ulong)uVar10;
  puVar13 = puVar8;
  if (uVar10 != 0) {
    do {
      uVar4 = *puVar13;
      if ((0xfffffffffffffffb < uVar4) || (uVar9 < uVar4 + 4)) goto LAB_020d4e28;
      uVar1 = (undefined4)puVar13[1];
      puVar13 = puVar13 + 2;
      *(uint *)(lVar3 + uVar4) =
           CONCAT13((char)uVar1,
                    CONCAT12((char)((uint)uVar1 >> 8),
                             CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      uVar11 = uVar11 - 1;
    } while (uVar11 != 0);
  }
  if (0x2f < (uint)(lVar7 - 0x10U)) {
    do {
      uVar11 = *puVar13;
      if ((0xfffffffffffffffb < uVar11) || (uVar9 < uVar11 + 4)) goto LAB_020d4e28;
      uVar1 = (undefined4)puVar13[1];
      *(uint *)(lVar3 + uVar11) =
           CONCAT13((char)uVar1,
                    CONCAT12((char)((uint)uVar1 >> 8),
                             CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      uVar11 = puVar13[2];
      if ((0xfffffffffffffffb < uVar11) || (uVar9 < uVar11 + 4)) goto LAB_020d4e28;
      uVar1 = (undefined4)puVar13[3];
      *(uint *)(lVar3 + uVar11) =
           CONCAT13((char)uVar1,
                    CONCAT12((char)((uint)uVar1 >> 8),
                             CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      uVar11 = puVar13[4];
      if ((0xfffffffffffffffb < uVar11) || (uVar9 < uVar11 + 4)) goto LAB_020d4e28;
      uVar1 = (undefined4)puVar13[5];
      *(uint *)(lVar3 + uVar11) =
           CONCAT13((char)uVar1,
                    CONCAT12((char)((uint)uVar1 >> 8),
                             CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
      uVar11 = puVar13[6];
      if ((0xfffffffffffffffb < uVar11) || (uVar9 < uVar11 + 4)) goto LAB_020d4e28;
      uVar1 = (undefined4)puVar13[7];
      puVar13 = puVar13 + 8;
      *(uint *)(lVar3 + uVar11) =
           CONCAT13((char)uVar1,
                    CONCAT12((char)((uint)uVar1 >> 8),
                             CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
    } while (puVar13 != (ulong *)((long)puVar8 + lVar7));
  }
  if (0x17 < uVar9) {
    *(undefined8 *)(lVar3 + 0x10) = uVar12;
    (*(code *)PTR_DAT_0415f3a8)(&UNK_00c89710,0x39);
    return;
  }
LAB_020d4e38:
  (*(code *)PTR_DAT_0415a1e0)(0x10,0x18,uVar9,&UNK_0401a868);
  pcVar5 = (code *)swi(3);
  (*pcVar5)();
  return;
LAB_020d4e28:
  (*(code *)PTR_DAT_0415a1e0)();
  uVar9 = extraout_RDX;
  goto LAB_020d4e38;
}

