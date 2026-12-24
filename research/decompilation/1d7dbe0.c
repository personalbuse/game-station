
undefined8 FUN_01e7dbe0(undefined8 param_1,long param_2,ulong param_3)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined *puVar3;
  undefined1 **ppuStack_b8;
  undefined *puStack_b0;
  undefined8 uStack_a8;
  undefined8 *puStack_98;
  undefined *puStack_90;
  undefined8 uStack_88;
  long *plStack_80;
  undefined *puStack_78;
  undefined1 **ppuStack_70;
  undefined *puStack_68;
  undefined1 *puStack_60;
  undefined *puStack_58;
  long lStack_50;
  long lStack_48;
  undefined8 uStack_40;
  
  puVar3 = PTR_DAT_0415c408;
  if (param_3 < 0x14) {
    (*(code *)PTR_DAT_0415a1e0)(0x10,0x14,param_3,&UNK_04004038);
  }
  else {
    uVar1 = *(undefined4 *)(param_2 + 0x10);
    ppuStack_b8 = (undefined1 **)
                  CONCAT44(ppuStack_b8._4_4_,
                           CONCAT13((char)uVar1,
                                    CONCAT12((char)((uint)uVar1 >> 8),
                                             CONCAT11((char)((uint)uVar1 >> 0x10),
                                                      (char)((uint)uVar1 >> 0x18)))));
    puStack_78 = PTR_DAT_0415c408;
    plStack_80 = (long *)&ppuStack_b8;
    (*(code *)PTR_DAT_0415a4f8)(&lStack_48,&UNK_003f1768,&plStack_80);
    if (0x17 < param_3) {
      uVar1 = *(undefined4 *)(param_2 + 0x14);
      puStack_98 = (undefined8 *)
                   CONCAT44(puStack_98._4_4_,
                            CONCAT13((char)uVar1,
                                     CONCAT12((char)((uint)uVar1 >> 8),
                                              CONCAT11((char)((uint)uVar1 >> 0x10),
                                                       (char)((uint)uVar1 >> 0x18)))));
      puStack_b0 = puVar3;
      ppuStack_b8 = (undefined1 **)&puStack_98;
      (*(code *)PTR_DAT_0415a4f8)(&plStack_80,&UNK_003f1768,&ppuStack_b8);
      puStack_98 = plStack_80;
      puStack_90 = puStack_78;
      uStack_88 = ppuStack_70;
      if (0x3e < param_3) {
        lStack_50 = param_2 + 0x3e;
        ppuStack_b8 = (undefined1 **)&lStack_50;
        puStack_b0 = &UNK_021548f0;
        (*(code *)PTR_DAT_0415a4f8)(&plStack_80,&UNK_003f19e8,&ppuStack_b8);
        ppuStack_b8 = (undefined1 **)plStack_80;
        puStack_b0 = puStack_78;
        uStack_a8 = ppuStack_70;
        puStack_78 = &UNK_01e91960;
        puStack_68 = &UNK_01e91960;
        puStack_58 = &UNK_01e91960;
        plStack_80 = &lStack_48;
        ppuStack_70 = (undefined1 **)&puStack_98;
        puStack_60 = (undefined1 *)&ppuStack_b8;
        (*(code *)PTR_DAT_0415a4f8)(param_1,&UNK_00399b74,&plStack_80);
        if (ppuStack_b8 != (undefined1 **)0x0) {
          (*(code *)PTR_DAT_0415a198)(puStack_b0);
        }
        if ((undefined1 **)puStack_98 != (undefined1 **)0x0) {
          (*(code *)PTR_DAT_0415a198)(puStack_90);
        }
        if (lStack_48 != 0) {
          (*(code *)PTR_DAT_0415a198)(uStack_40);
        }
        return param_1;
      }
      (*(code *)PTR_DAT_0415a238)(0x3e,param_3,&UNK_04004068);
      goto LAB_01e7ddaf;
    }
  }
  (*(code *)PTR_DAT_0415a1e0)(0x14,0x18,param_3,&UNK_04004050);
LAB_01e7ddaf:
                    /* WARNING: Does not return */
  pcVar2 = (code *)invalidInstructionException();
  (*pcVar2)();
}

