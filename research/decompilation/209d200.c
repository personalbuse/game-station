
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long FUN_0219d200(long param_1,char param_2)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  uint uVar4;
  undefined8 **ppuVar5;
  code *pcVar6;
  undefined5 uVar7;
  char cVar8;
  char cVar9;
  uint uVar10;
  undefined *puVar11;
  undefined8 *puVar12;
  undefined1 *puVar13;
  long lVar14;
  long *plVar15;
  undefined8 uVar16;
  int iVar17;
  int iVar18;
  undefined *puVar19;
  undefined8 in_R9;
  bool bVar20;
  undefined1 auVar21 [16];
  undefined8 **ppuStack_3b0;
  undefined8 **ppuStack_3a8;
  undefined8 **ppuStack_3a0;
  undefined8 *puStack_398;
  undefined8 uStack_390;
  undefined *puStack_380;
  undefined8 uStack_378;
  undefined *puStack_370;
  undefined8 uStack_368;
  char acStack_360 [8];
  undefined8 uStack_358;
  undefined8 uStack_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  undefined8 *puStack_338;
  long lStack_330;
  undefined8 uStack_328;
  long lStack_320;
  long lStack_318;
  long lStack_310;
  long lStack_308;
  char cStack_300;
  char cStack_2ff;
  byte bStack_2fe;
  undefined1 uStack_2fd;
  undefined4 uStack_2fc;
  uint uStack_2f8;
  byte bStack_2f4;
  undefined1 uStack_2f3;
  undefined2 uStack_2f2;
  undefined8 **ppuStack_1b0;
  undefined8 *puStack_1a8;
  long lStack_1a0;
  undefined1 uStack_130;
  
  func_0x01dcc1b0(0x20);
  cVar8 = (*(code *)PTR_DAT_0415de90)();
  if (cVar8 == '\0') {
    (*(code *)PTR_DAT_0415a6f0)(&UNK_00456400,0x31,&UNK_04001f30);
LAB_0219d611:
    puVar11 = &UNK_04024d08;
    ppuStack_3a0 = (undefined8 ***)0x39;
    puVar19 = &UNK_00ca5936;
  }
  else {
    puStack_380 = &DAT_00c90310;
    uStack_378 = 0x24;
    puStack_370 = &UNK_00c90334;
    uStack_368 = 1;
    puStack_338 = _DAT_00c90310;
    lStack_330 = _UNK_00c90318;
    uStack_328 = _UNK_00c90320;
    lStack_320 = _UNK_00c90328;
    lStack_318 = CONCAT35(lStack_318._5_3_,0x444e414d);
    (*(code *)PTR_DAT_0415ae00)(acStack_360,&puStack_338,0x25);
    if (acStack_360[0] == '\0') {
      uStack_348 = uStack_358;
      uStack_340 = uStack_350;
      ppuStack_1b0 = (undefined8 **)CONCAT62(ppuStack_1b0._2_6_,0x31);
      (*(code *)PTR_DAT_0415ae00)(&puStack_398,&ppuStack_1b0,2);
      if ((int)puStack_398 == 1) goto LAB_0219d662;
      puVar11 = (undefined *)func_0x031a5e20(&uStack_348,uStack_390);
      if (puVar11 != (undefined *)0x0) goto LAB_0219d669;
      puVar12 = (undefined8 *)(*(code *)PTR_DAT_0415a1f8)(9,1);
      if (puVar12 == (undefined8 *)0x0) goto LAB_0219d681;
      *puVar12 = 0x3436726568706f67;
      ppuStack_1b0 = (undefined8 **)0x9;
      lStack_1a0 = 8;
      ppuStack_3a0 = &ppuStack_1b0;
      puStack_1a8 = puVar12;
      auVar21 = (*(code *)PTR_DAT_0415b320)();
      puVar13 = auVar21._0_8_;
      uVar4 = *(uint *)(param_1 + 0x4b1ec);
      bVar1 = *(byte *)(param_1 + 0x4b1f0);
      uVar7 = *(undefined5 *)(param_1 + 0x4b1ec);
      uVar10 = uVar4;
      if ((bVar1 & 1) != 0) {
        uVar10 = 2;
      }
      bVar2 = *(byte *)(param_1 + 0x4b4a8);
      if (uVar4 < 2) {
        uVar10 = 2;
      }
      cVar8 = *(char *)(param_1 + 0xa2e);
      cVar3 = *(char *)(param_1 + 0x4b4a9);
      if (cVar8 == '\0') {
        iVar18 = 0x140;
        if (cVar3 != '\0') {
          iVar18 = 0x1aa;
        }
        iVar18 = iVar18 * uVar10;
        iVar17 = 0xf0;
      }
      else {
        iVar18 = uVar10 * 0x180;
        if (cVar3 != '\0') {
          iVar18 = uVar10 << 9;
        }
        iVar17 = 0x120;
      }
      ppuStack_3b0 = &puStack_1a8;
      lVar14 = (*(code *)PTR_DAT_04160180)(puVar13,iVar18,iVar17 * uVar10,(ulong)bVar2 + 0x10000220)
      ;
      *(long *)(param_1 + 0x4b480) = lVar14;
      ppuStack_3a8 = &puStack_338;
      if (lVar14 == 0) goto LAB_0219d691;
      cVar9 = (*(code *)PTR_DAT_04160188)(lVar14);
      if (cVar9 != '\0') {
        (*(code *)PTR_DAT_04160190)();
        puStack_338 = *(undefined8 **)(param_1 + 0xa68);
        uStack_2fd = 0;
        if (param_2 == '\0') {
          uStack_2fd = (undefined1)*(undefined4 *)(param_1 + 0x4b1f4);
        }
        lStack_320 = param_1 + _DAT_0033d260;
        lStack_318 = param_1 + _UNK_0033d268;
        lStack_310 = param_1 + _UNK_0033d270;
        lStack_308 = param_1 + _UNK_0033d278;
        lStack_330 = param_1 + 0x1020;
        uStack_2f3 = *(undefined1 *)(param_1 + 0x4b1f5);
        uStack_328 = CONCAT44(uStack_328._4_4_,*(undefined4 *)(param_1 + 0xb18));
        uStack_2fc = CONCAT31(uStack_2fc._1_3_,*(undefined1 *)(param_1 + 0x4b1f1));
        cStack_300 = cVar8;
        cStack_2ff = cVar3;
        bStack_2fe = bVar2;
        uStack_2f8 = uVar4;
        bStack_2f4 = bVar1;
        cVar8 = (*(code *)PTR_DAT_04160198)
                          (lVar14,&UNK_00c90342,0x155f4,*(undefined4 *)(param_1 + 0x4b408),
                           *(undefined1 *)(param_1 + 0x4b450),in_R9,puStack_338,lStack_330,
                           uStack_328,lStack_320,lStack_318,lStack_310,lStack_308,
                           CONCAT44(uStack_2fc,
                                    CONCAT13(uStack_2fd,CONCAT12(bVar2,CONCAT11(cVar3,cVar8)))),
                           CONCAT26(uStack_2f2,CONCAT15(uStack_2f3,uVar7)));
        if (cVar8 != '\0') {
          ppuVar5 = *(undefined8 ***)(param_1 + 0x4b490);
          *(undefined8 *)(param_1 + 0x4b490) = 0;
          if (ppuVar5 == (undefined8 **)0x0) {
            (*(code *)PTR_DAT_0415a200)(&UNK_04024c78);
          }
          else {
            puVar12 = *(undefined8 **)(param_1 + 0x4b4a0);
            *(undefined8 *)(param_1 + 0x4b4a0) = 0;
            puStack_398 = ppuVar5;
            if (puVar12 != (undefined8 *)0x0) {
              uStack_130 = 0;
              ppuStack_1b0 = ppuVar5;
              puStack_1a8 = puVar12;
              plVar15 = (long *)func_0x01f0c810(&ppuStack_1b0,&UNK_04024ca8);
              LOCK();
              lVar14 = *plVar15;
              bVar20 = lVar14 == 0xcc;
              if (bVar20) {
                *plVar15 = 0x84;
                lVar14 = 0xcc;
              }
              UNLOCK();
              if (!bVar20) {
                lVar14 = (**(code **)(plVar15[2] + 0x20))();
              }
              *puVar13 = 0;
              if (auVar21._8_8_ != 0) {
                lVar14 = (*(code *)PTR_DAT_0415a198)(puVar13);
              }
              return lVar14;
            }
            (*(code *)PTR_DAT_0415a200)(&UNK_04024c90);
          }
          goto LAB_0219d7f9;
        }
        goto LAB_0219d611;
      }
      lVar14 = (*(code *)PTR_DAT_0415de88)();
      if (lVar14 != 0) {
        uVar16 = (*(code *)PTR_strlen_0415b328)(lVar14);
        (*(code *)PTR_DAT_0415aa20)(&ppuStack_1b0,lVar14,uVar16);
        lVar14 = lStack_1a0;
        puVar12 = puStack_1a8;
        if ((char)ppuStack_1b0 == '\0') goto LAB_0219d757;
        puVar11 = &UNK_04024cd8;
        goto LAB_0219d7c9;
      }
      lVar14 = 0xd;
      puVar12 = (undefined8 *)&UNK_00c90335;
LAB_0219d757:
      puVar11 = &UNK_04024cf0;
      puVar19 = &UNK_0035a6eb;
      puStack_338 = puVar12;
      lStack_330 = lVar14;
    }
    else {
LAB_0219d662:
      puVar11 = &UNK_040e7b10;
LAB_0219d669:
      func_0x01d05440(&puStack_380,&puStack_370,puVar11);
LAB_0219d681:
      (*(code *)PTR_DAT_0415a1e8)(1,9);
LAB_0219d691:
      lVar14 = (*(code *)PTR_DAT_0415de88)();
      if (lVar14 == 0) {
        lVar14 = 0xd;
        puVar12 = (undefined8 *)&UNK_00c90335;
      }
      else {
        uVar16 = (*(code *)PTR_strlen_0415b328)(lVar14);
        (*(code *)PTR_DAT_0415aa20)(&ppuStack_1b0,lVar14,uVar16);
        lVar14 = lStack_1a0;
        puVar12 = puStack_1a8;
        if ((int)ppuStack_1b0 == 1) {
          puVar11 = &UNK_04024d20;
LAB_0219d7c9:
          puVar12 = ppuStack_3b0[1];
          *ppuStack_3a8 = *ppuStack_3b0;
          ppuStack_3a8[1] = puVar12;
          (*(code *)PTR_DAT_0415a318)(&UNK_00c8fd31,0x2b,ppuStack_3a8,&UNK_04024308,puVar11);
          goto LAB_0219d7f9;
        }
      }
      puVar11 = &UNK_04024d38;
      puVar19 = &UNK_0035fda6;
      puStack_338 = puVar12;
      lStack_330 = lVar14;
    }
    ppuStack_1b0 = &puStack_338;
    ppuStack_3a0[1] = (undefined8 *)&UNK_02154870;
  }
  (*(code *)PTR_DAT_0415a6f0)(puVar19,ppuStack_3a0,puVar11);
LAB_0219d7f9:
                    /* WARNING: Does not return */
  pcVar6 = (code *)invalidInstructionException();
  (*pcVar6)();
}

