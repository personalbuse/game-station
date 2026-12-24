
void FUN_01e7f2a0(long param_1,long param_2,ulong param_3)

{
  short *psVar1;
  undefined *puVar2;
  undefined2 *puVar3;
  long unaff_RBX;
  long unaff_R12;
  ulong uVar4;
  long lVar5;
  long lVar6;
  ulong unaff_R15;
  undefined1 **ppuStack_160;
  undefined8 **ppuStack_158;
  short *psStack_150;
  long lStack_148;
  undefined *puStack_140;
  long lStack_138;
  undefined *puStack_130;
  undefined8 uStack_128;
  byte *pbStack_120;
  undefined *puStack_118;
  long lStack_110;
  byte bStack_108;
  undefined7 uStack_107;
  undefined8 uStack_100;
  ulong uStack_f8;
  long lStack_f0;
  ulong uStack_e8;
  ulong uStack_e0;
  undefined1 auStack_d8 [24];
  undefined1 auStack_c0 [24];
  undefined1 auStack_a8 [24];
  undefined1 auStack_90 [24];
  undefined1 auStack_78 [24];
  undefined1 auStack_60 [24];
  undefined1 auStack_48 [24];
  
  if (param_3 < 0x3e) {
    (*(code *)PTR_DAT_0415a1e0)(0x3c,0x3e,param_3,&UNK_040040b0);
LAB_01e7fe9e:
    func_0x02004500(unaff_R12,0,unaff_R15,1,1);
    lVar5 = *(long *)(unaff_RBX + 0x2e0);
LAB_01e7f935:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x2d8) + lVar5,param_3,unaff_R15);
  }
  else {
    psVar1 = *(short **)(param_1 + 0x248);
    lVar5 = *(long *)(param_1 + 0x250);
    (*(code *)PTR_DAT_0415aa20)(&ppuStack_158,param_2 + 0x3c,2);
    if ((((char)ppuStack_158 == '\0') && (lStack_148 == 2)) && (*psStack_150 == 0x4445)) {
      if (param_3 < 0x40) {
        (*(code *)PTR_DAT_0415a238)(0x3f,param_3,&UNK_040040c8);
LAB_01e80021:
        uVar4 = 1;
        puVar3 = (undefined2 *)func_0x01e733a0(1,1);
        *(undefined1 *)puVar3 = 3;
      }
      else {
        bStack_108 = *(byte *)(param_2 + 0x3f) >> 4;
        uVar4 = (ulong)bStack_108;
        switch(uVar4) {
        case 0:
          puVar3 = (undefined2 *)0x1;
          break;
        case 1:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) {
LAB_01e7ff9d:
            (*(code *)PTR_DAT_0415a270)(1,1);
            goto LAB_01e7ffad;
          }
          *(undefined1 *)puVar3 = 0;
          break;
        case 2:
LAB_01e7f842:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) goto LAB_01e7ff9d;
          *(undefined1 *)puVar3 = 1;
          break;
        case 3:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) goto LAB_01e7ff9d;
          *(undefined1 *)puVar3 = 2;
          break;
        case 4:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) goto LAB_01e7ff9d;
          *(undefined1 *)puVar3 = 3;
          break;
        case 5:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) goto LAB_01e7ff9d;
          *(undefined1 *)puVar3 = 5;
          break;
        case 6:
          uVar4 = 1;
          puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(1,1);
          if (puVar3 == (undefined2 *)0x0) goto LAB_01e7ff9d;
          *(undefined1 *)puVar3 = 4;
          break;
        default:
          goto LAB_01e7ffbd;
        }
      }
    }
    else {
      if (lVar5 == 3) {
        if (((((((char)psVar1[1] == '7' && *psVar1 == 0x424e) ||
               ((char)psVar1[1] == 'T' && *psVar1 == 0x474e)) ||
              (((char)psVar1[1] == 'U' && *psVar1 == 0x464e ||
               (((char)psVar1[1] == 'W' && *psVar1 == 0x434e ||
                ((char)psVar1[1] == 'Z' && *psVar1 == 0x434e)))))) ||
             ((char)psVar1[1] == '6' && *psVar1 == 0x444e)) ||
            (((((char)psVar1[1] == 'O' && *psVar1 == 0x444e ||
               ((char)psVar1[1] == '2' && *psVar1 == 0x444e)) ||
              ((char)psVar1[1] == 'D' && *psVar1 == 0x334e)) ||
             (((char)psVar1[1] == 'X' && *psVar1 == 0x4d4e ||
              ((char)psVar1[1] == 'C' && *psVar1 == 0x474e)))))) ||
           (((((char)psVar1[1] == 'M' && *psVar1 == 0x494e ||
              (((char)psVar1[1] == 'B' && *psVar1 == 0x4e4e ||
               ((char)psVar1[1] == 'V' && *psVar1 == 0x4d4e)))) ||
             (((char)psVar1[1] == '8' && *psVar1 == 0x4d4e ||
              (((((char)psVar1[1] == 'V' && *psVar1 == 0x454e ||
                 ((char)psVar1[1] == 'P' && *psVar1 == 0x504e)) ||
                ((char)psVar1[1] == 'B' && *psVar1 == 0x554e)) ||
               (((char)psVar1[1] == 'D' && *psVar1 == 0x504e ||
                ((char)psVar1[1] == 'Z' && *psVar1 == 0x524e)))))))) ||
            (((char)psVar1[1] == '7' && *psVar1 == 0x524e ||
             (((char)psVar1[1] == 'P' && *psVar1 == 0x454e ||
              ((char)psVar1[1] == 'S' && *psVar1 == 0x594e)))))))) goto LAB_01e7f842;
        if ((((char)psVar1[1] != 'C' || *psVar1 != 0x434e) &&
            (((((char)psVar1[1] != 'A' || *psVar1 != 0x444e &&
               ((char)psVar1[1] != 'F' || *psVar1 != 0x414e)) &&
              ((char)psVar1[1] != 'F' || *psVar1 != 0x4a4e)) &&
             ((((char)psVar1[1] != 'J' || *psVar1 != 0x4b4e &&
               ((char)psVar1[1] != 'S' || *psVar1 != 0x5a4e)) &&
              (((char)psVar1[1] != '6' || *psVar1 != 0x4d4e &&
               (((char)psVar1[1] != 'K' || *psVar1 != 0x434e &&
                ((char)psVar1[1] != 'Q' || *psVar1 != 0x4d4e)))))))))) &&
           (((char)psVar1[1] != 'N' || *psVar1 != 0x504e &&
            (((((((char)psVar1[1] != 'F' || *psVar1 != 0x504e &&
                 ((char)psVar1[1] != 'O' || *psVar1 != 0x504e)) &&
                ((char)psVar1[1] != '2' || *psVar1 != 0x5043)) &&
               (((char)psVar1[1] != '3' || *psVar1 != 0x504e &&
                ((char)psVar1[1] != 'H' || *psVar1 != 0x524e)))) &&
              (((char)psVar1[1] != 'Q' || *psVar1 != 0x534e &&
               (((char)psVar1[1] != '9' || *psVar1 != 0x544e &&
                ((char)psVar1[1] != '4' || *psVar1 != 0x574e)))))) &&
             ((char)psVar1[1] != 'P' || *psVar1 != 0x444e)))))) {
          if ((char)psVar1[1] == 'Z' && *psVar1 == 0x4443) goto LAB_01e80021;
          if ((char)psVar1[1] == 'Q' && *psVar1 == 0x504e) {
            puVar3 = (undefined2 *)0x1;
            uVar4 = 0;
            goto LAB_01e7f867;
          }
          goto LAB_01e7f7df;
        }
      }
      else {
LAB_01e7f7df:
        uVar4 = 2;
        puVar3 = (undefined2 *)(*(code *)PTR_DAT_0415a1f8)(2,1);
        if (puVar3 != (undefined2 *)0x0) {
          *puVar3 = 0x200;
          goto LAB_01e7f867;
        }
LAB_01e7ffad:
        (*(code *)PTR_DAT_0415a270)(1,2);
LAB_01e7ffbd:
        pbStack_120 = &bStack_108;
        puStack_118 = PTR_DAT_0415a4f0;
        (*(code *)PTR_DAT_0415a6f0)(&UNK_0035036e,&pbStack_120,&UNK_040040e0);
      }
      uVar4 = 1;
      puVar3 = (undefined2 *)func_0x01e733a0(1,1);
      *(undefined1 *)puVar3 = 5;
    }
LAB_01e7f867:
    if (*(long *)(param_1 + 0x2b8) != 0) {
      (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x2c0));
    }
    *(ulong *)(param_1 + 0x2b8) = uVar4;
    *(undefined2 **)(param_1 + 0x2c0) = puVar3;
    *(ulong *)(param_1 + 0x2c8) = uVar4;
    puVar2 = PTR_DAT_0415c4b0;
    (*(code *)PTR_DAT_0415c4b0)
              (&lStack_f0,*(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
               &UNK_0067d57d,5);
    (*(code *)puVar2)(&bStack_108,*(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
                      &UNK_0067d679,6);
    (*(code *)PTR_FUN_0415f518)(&pbStack_120,param_2,param_3);
    ppuStack_160 = &pbStack_120;
    if (lStack_110 == 0) {
      ppuStack_160 = (byte **)(param_1 + 0x240);
    }
    unaff_R12 = param_1 + 0x2d0;
    *(undefined8 *)(param_1 + 0x2e0) = 0;
    unaff_RBX = param_1;
    param_3 = uStack_e8;
    unaff_R15 = uStack_e0;
    if (*(ulong *)(param_1 + 0x2d0) < uStack_e0) goto LAB_01e7fe9e;
    lVar5 = 0;
    if (uStack_e0 != 0) goto LAB_01e7f935;
  }
  *(ulong *)(unaff_RBX + 0x2e0) = lVar5 + unaff_R15;
  lVar5 = unaff_RBX + 600;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_d8,&UNK_003e719a,&ppuStack_158);
  func_0x02254de0(unaff_R12,auStack_d8);
  *(undefined8 *)(unaff_RBX + 0x2f8) = 0;
  if (*(ulong *)(unaff_RBX + 0x2e8) < unaff_R15) {
    func_0x02004500(unaff_RBX + 0x2e8,0,unaff_R15,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x2f8);
LAB_01e7f9d4:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x2f0) + lVar6,param_3,unaff_R15);
  }
  else {
    lVar6 = 0;
    if (unaff_R15 != 0) goto LAB_01e7f9d4;
  }
  *(ulong *)(unaff_RBX + 0x2f8) = lVar6 + unaff_R15;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_c0,&UNK_003a36e0,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x2e8,auStack_c0);
  *(undefined8 *)(unaff_RBX + 0x310) = 0;
  if (*(ulong *)(unaff_RBX + 0x300) < unaff_R15) {
    func_0x02004500(unaff_RBX + 0x300,0,unaff_R15,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x310);
LAB_01e7fa6c:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x308) + lVar6,param_3,unaff_R15);
  }
  else {
    lVar6 = 0;
    if (unaff_R15 != 0) goto LAB_01e7fa6c;
  }
  *(ulong *)(unaff_RBX + 0x310) = lVar6 + unaff_R15;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_a8,&UNK_00399b7e,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x300,auStack_a8);
  *(undefined8 *)(unaff_RBX + 0x328) = 0;
  if (*(ulong *)(unaff_RBX + 0x318) < unaff_R15) {
    func_0x02004500(unaff_RBX + 0x318,0,unaff_R15,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x328);
LAB_01e7fb04:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 800) + lVar6,param_3,unaff_R15);
  }
  else {
    lVar6 = 0;
    if (unaff_R15 != 0) goto LAB_01e7fb04;
  }
  *(ulong *)(unaff_RBX + 0x328) = lVar6 + unaff_R15;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_90,&UNK_003ec25b,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x318,auStack_90);
  *(undefined8 *)(unaff_RBX + 0x340) = 0;
  if (*(ulong *)(unaff_RBX + 0x330) < unaff_R15) {
    func_0x02004500(unaff_RBX + 0x330,0,unaff_R15,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x340);
LAB_01e7fb9c:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x338) + lVar6,param_3,unaff_R15);
  }
  else {
    lVar6 = 0;
    if (unaff_R15 != 0) goto LAB_01e7fb9c;
  }
  *(ulong *)(unaff_RBX + 0x340) = lVar6 + unaff_R15;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_78,&UNK_0037fc74,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x330,auStack_78);
  *(undefined8 *)(unaff_RBX + 0x358) = 0;
  if (*(ulong *)(unaff_RBX + 0x348) < unaff_R15) {
    func_0x02004500(unaff_RBX + 0x348,0,unaff_R15,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x358);
LAB_01e7fc34:
    (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x350) + lVar6,param_3,unaff_R15);
  }
  else {
    lVar6 = 0;
    if (unaff_R15 != 0) goto LAB_01e7fc34;
  }
  *(ulong *)(unaff_RBX + 0x358) = lVar6 + unaff_R15;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_60,&UNK_0037521e,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x348,auStack_60);
  uStack_128 = uStack_100;
  *(undefined8 *)(unaff_RBX + 0x370) = 0;
  if (*(ulong *)(unaff_RBX + 0x360) < uStack_f8) {
    func_0x02004500(unaff_RBX + 0x360,0,uStack_f8,1,1);
    lVar6 = *(long *)(unaff_RBX + 0x370);
  }
  else {
    lVar6 = 0;
    if (uStack_f8 == 0) goto LAB_01e7fcf6;
  }
  (*(code *)PTR_memcpy_0415a260)(*(long *)(unaff_RBX + 0x368) + lVar6,uStack_128,uStack_f8);
LAB_01e7fcf6:
  *(ulong *)(unaff_RBX + 0x370) = lVar6 + uStack_f8;
  lStack_138 = unaff_RBX + 0x448;
  ppuStack_158 = &ppuStack_160;
  psStack_150 = (short *)&UNK_01f567f0;
  puStack_140 = &UNK_01e91960;
  puStack_130 = PTR_DAT_0415abe8;
  lStack_148 = lVar5;
  (*(code *)PTR_DAT_0415a4f8)(auStack_48,&UNK_003ec265,&ppuStack_158);
  func_0x02254de0(unaff_RBX + 0x360,auStack_48);
  if (pbStack_120 != (byte *)0x0) {
    (*(code *)PTR_DAT_0415a198)(puStack_118);
  }
  if (CONCAT71(uStack_107,bStack_108) != 0) {
    (*(code *)PTR_DAT_0415a198)(uStack_128);
  }
  if (lStack_f0 != 0) {
    (*(code *)PTR_DAT_0415a198)(param_3);
  }
  return;
}

