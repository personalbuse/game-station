
void FUN_01e7c220(long param_1,long *param_2,char param_3)

{
  code *pcVar1;
  undefined8 uVar2;
  long lVar3;
  ulong uVar4;
  long lVar5;
  char cVar6;
  ulong uVar7;
  ulong uVar8;
  undefined1 uVar9;
  long lVar10;
  long lVar11;
  ulong uVar12;
  long lStack_178;
  ulong uStack_170;
  undefined1 uStack_168;
  undefined7 uStack_167;
  undefined1 uStack_160;
  undefined7 uStack_15f;
  undefined1 uStack_158;
  undefined7 uStack_157;
  long lStack_150;
  short sStack_148;
  undefined6 uStack_146;
  ulong uStack_140;
  long lStack_138;
  long lStack_130;
  ulong uStack_120;
  long lStack_118;
  long lStack_110;
  ulong uStack_108;
  undefined8 uStack_100;
  long lStack_f8;
  ulong uStack_f0;
  undefined8 uStack_e8;
  long lStack_e0;
  ulong uStack_d8;
  undefined8 uStack_d0;
  ulong uStack_c8;
  ulong uStack_c0;
  undefined8 uStack_b8;
  long lStack_b0;
  ulong uStack_a8;
  undefined8 uStack_a0;
  short asStack_98 [4];
  ulong uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  ulong uStack_78;
  long lStack_70;
  undefined8 uStack_68;
  undefined7 uStack_60;
  undefined1 uStack_59;
  undefined7 uStack_58;
  undefined8 uStack_48;
  undefined7 uStack_40;
  undefined1 uStack_39;
  undefined7 uStack_38;
  
  if ((*param_2 == -1) || (param_2[0x59] == 0)) {
    (*(code *)PTR_DAT_0415dd28)
              (&lStack_f8,*(undefined8 *)(param_1 + 0x2d8),*(undefined8 *)(param_1 + 0x2e0));
    lVar11 = lStack_f8;
    if (lStack_f8 != -1) {
      if (*(long *)(param_1 + 0x378) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x380));
      }
      *(undefined8 *)(param_1 + 0x388) = uStack_e8;
      *(long *)(param_1 + 0x378) = lStack_f8;
      *(ulong *)(param_1 + 0x380) = uStack_f0;
    }
    (*(code *)PTR_DAT_0415dd28)
              (&lStack_e0,*(undefined8 *)(param_1 + 0x2f0),*(undefined8 *)(param_1 + 0x2f8));
    lVar10 = lStack_e0;
    if (lStack_e0 != -1) {
      if (*(long *)(param_1 + 0x398) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3a0));
      }
      *(undefined8 *)(param_1 + 0x3a8) = uStack_d0;
      *(long *)(param_1 + 0x398) = lStack_e0;
      *(ulong *)(param_1 + 0x3a0) = uStack_d8;
    }
    (*(code *)PTR_DAT_0415dd28)
              (&uStack_c8,*(undefined8 *)(param_1 + 0x308),*(undefined8 *)(param_1 + 0x310));
    uStack_120 = uStack_c8;
    if (uStack_c8 != 0xffffffffffffffff) {
      if (*(long *)(param_1 + 0x3b8) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3c0));
      }
      *(undefined8 *)(param_1 + 0x3c8) = uStack_b8;
      *(ulong *)(param_1 + 0x3b8) = uStack_c8;
      *(ulong *)(param_1 + 0x3c0) = uStack_c0;
    }
    (*(code *)PTR_DAT_0415dd28)
              (&lStack_b0,*(undefined8 *)(param_1 + 800),*(undefined8 *)(param_1 + 0x328));
    lStack_118 = lStack_b0;
    if (lStack_b0 != -1) {
      if (*(long *)(param_1 + 0x3d8) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3e0));
      }
      *(undefined8 *)(param_1 + 1000) = uStack_a0;
      *(long *)(param_1 + 0x3d8) = lStack_b0;
      *(ulong *)(param_1 + 0x3e0) = uStack_a8;
    }
    (*(code *)PTR_DAT_0415dd28)
              (&lStack_110,*(undefined8 *)(param_1 + 0x338),*(undefined8 *)(param_1 + 0x340));
    lVar5 = lStack_110;
    if (lStack_110 != -1) {
      if (*(long *)(param_1 + 0x3f8) != 0) {
        (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x400));
      }
      *(undefined8 *)(param_1 + 0x408) = uStack_100;
      *(long *)(param_1 + 0x3f8) = lStack_110;
      *(ulong *)(param_1 + 0x400) = uStack_108;
    }
    (*(code *)PTR_DAT_0415dd28)
              (&sStack_148,*(undefined8 *)(param_1 + 0x350),*(undefined8 *)(param_1 + 0x358));
    uVar12 = uStack_140;
    lVar3 = CONCAT62(uStack_146,sStack_148);
    if (lVar3 == -1 || param_3 != -0x23) {
      if (lVar3 != -1) goto joined_r0x01e7c565;
      if ((1 < ((uint)uStack_140 & 3) - 2) && ((uStack_140 & 3) != 0)) {
        (**(code **)(uStack_140 + 0x17))(uStack_140 - 1);
      }
    }
    else {
      lStack_150 = lVar11;
      lStack_70 = lStack_138 + uStack_140;
      uStack_78 = uStack_140;
      func_0x02175050(&uStack_170,&uStack_78);
      uVar9 = uStack_168;
      uVar4 = uStack_170;
      lVar11 = lStack_150;
      if (uStack_170 != 0) {
        uStack_58 = uStack_157;
        uStack_68 = CONCAT17(uStack_160,uStack_167);
        uStack_60 = uStack_15f;
        uStack_59 = uStack_158;
        lVar11 = *(long *)(param_1 + 0x420);
        if ((lVar11 != 0) && (uVar7 = lVar11 * 8 & 0xfffffffffffffff0, lVar11 + uVar7 != -0x21)) {
          (*(code *)PTR_DAT_0415a198)((*(long *)(param_1 + 0x418) - uVar7) + -0x10);
        }
        *(ulong *)(param_1 + 0x418) = uVar4;
        *(undefined1 *)(param_1 + 0x420) = uVar9;
        *(undefined8 *)(param_1 + 0x421) = uStack_68;
        *(ulong *)(param_1 + 0x429) = CONCAT17(uStack_59,uStack_60);
        *(ulong *)(param_1 + 0x430) = CONCAT71(uStack_58,uStack_59);
        lVar11 = lStack_150;
      }
joined_r0x01e7c565:
      if (lVar3 != 0) {
        (*(code *)PTR_DAT_0415a198)(uVar12);
      }
    }
    if (((lVar5 == -1) && (1 < ((uint)uStack_108 & 3) - 2)) && ((uStack_108 & 3) != 0)) {
      (**(code **)(uStack_108 + 0x17))(uStack_108 - 1);
    }
    if (((lStack_118 == -1) && (1 < ((uint)uStack_a8 & 3) - 2)) && ((uStack_a8 & 3) != 0)) {
      (**(code **)(uStack_a8 + 0x17))(uStack_a8 - 1);
    }
    if (((uStack_120 == 0xffffffffffffffff) && (1 < ((uint)uStack_c0 & 3) - 2)) &&
       ((uStack_c0 & 3) != 0)) {
      (**(code **)(uStack_c0 + 0x17))(uStack_c0 - 1);
    }
    if (((lVar10 == -1) && (1 < ((uint)uStack_d8 & 3) - 2)) && ((uStack_d8 & 3) != 0)) {
      (**(code **)(uStack_d8 + 0x17))(uStack_d8 - 1);
    }
    if (((lVar11 == -1) && (1 < ((uint)uStack_f0 & 3) - 2)) && ((uStack_f0 & 3) != 0)) {
      (**(code **)(uStack_f0 + 0x17))(uStack_f0 - 1);
    }
    if (*param_2 == -1) {
      return;
    }
    if (param_2[0x59] == 0) {
      func_0x01f4c770(param_2,&UNK_0067d658,3,*(undefined8 *)(param_1 + 0x380),
                      *(undefined8 *)(param_1 + 0x388));
      if (*param_2 == -1) {
        (*(code *)PTR_DAT_0415a200)(&UNK_04003f30);
LAB_01e7ce95:
        (*(code *)PTR_DAT_0415a200)(&UNK_04003f48);
LAB_01e7cea2:
        (*(code *)PTR_DAT_0415a200)(&UNK_04003f60);
      }
      else {
        func_0x01f4c770(param_2,&UNK_0067d65b,3,*(undefined8 *)(param_1 + 0x3a0),
                        *(undefined8 *)(param_1 + 0x3a8));
        if (*param_2 == -1) goto LAB_01e7ce95;
        func_0x01f4c770(param_2,&UNK_0067d65e,3,*(undefined8 *)(param_1 + 0x3c0),
                        *(undefined8 *)(param_1 + 0x3c8));
        if (*param_2 == -1) goto LAB_01e7cea2;
        func_0x01f4c770(param_2,&UNK_0067d661,3,*(undefined8 *)(param_1 + 0x3e0),
                        *(undefined8 *)(param_1 + 1000));
        lVar11 = *(long *)(param_1 + 0x408);
        if (lVar11 == 0) {
LAB_01e7cc1f:
          lStack_178 = 1;
          uVar12 = 0;
          lVar11 = *param_2;
        }
        else {
          uStack_170 = *(ulong *)(param_1 + 0x400);
          uStack_168 = (undefined1)lVar11;
          uStack_167 = (undefined7)((ulong)lVar11 >> 8);
          uStack_160 = 8;
          uStack_15f = 0x338c;
          uStack_158 = 4;
          uStack_157 = 0;
          func_0x01e7de00(&sStack_148,&uStack_170,1);
          if (sStack_148 != -1) {
            if (sStack_148 == 1) {
              if ((uStack_140 != 0xffffffffffffffff) && (uStack_140 != 0)) {
                (*(code *)PTR_DAT_0415a198)(lStack_138);
              }
            }
            else if (((sStack_148 == 0) && (1 < ((uint)uStack_140 & 3) - 2)) &&
                    ((uStack_140 & 3) != 0)) {
              (**(code **)(uStack_140 + 0x17))(uStack_140 - 1);
            }
            goto LAB_01e7cc1f;
          }
          lVar11 = *param_2;
          lStack_178 = lStack_138;
          uVar12 = uStack_140;
        }
        if (lVar11 == -1) {
          (*(code *)PTR_DAT_0415a200)(&UNK_04003f78);
          goto LAB_01e7cebc;
        }
        func_0x01f4c770(param_2,&UNK_0067d664,3,lStack_178);
        lVar11 = 1;
        if (*(long *)(param_1 + 0x430) == 0) {
LAB_01e7cd76:
          lVar10 = 0;
          uVar7 = 0;
        }
        else {
          uStack_170 = 0;
          uStack_168 = 1;
          uStack_167 = 0;
          uStack_160 = 0;
          uStack_15f = 0;
          cVar6 = func_0x01f13ea0(&uStack_170,param_1 + 0x418);
          uVar4 = uStack_170;
          if (cVar6 != -1) {
            if (uStack_170 != 0) {
              (*(code *)PTR_DAT_0415a198)(CONCAT71(uStack_167,uStack_168));
            }
            goto LAB_01e7cd76;
          }
          if (uStack_170 == 0xffffffffffffffff) goto LAB_01e7cd76;
          uVar8 = CONCAT71(uStack_167,uStack_168);
          uStack_168 = uStack_160;
          uStack_167 = uStack_15f;
          uStack_160 = 8;
          uStack_15f = 0x338c;
          uStack_158 = 4;
          uStack_157 = 0;
          uStack_170 = uVar8;
          func_0x01e7de00(&sStack_148,&uStack_170,1);
          uVar7 = uStack_140;
          lVar10 = lStack_130;
          lVar11 = lStack_138;
          if (sStack_148 != -1) {
            if (sStack_148 == 1) {
              if ((uStack_140 != 0xffffffffffffffff) && (uStack_140 != 0)) {
                (*(code *)PTR_DAT_0415a198)(lStack_138);
              }
            }
            else if (((sStack_148 == 0) && (1 < ((uint)uStack_140 & 3) - 2)) &&
                    ((uStack_140 & 3) != 0)) {
              (**(code **)(uStack_140 + 0x17))(uStack_140 - 1);
            }
            uVar7 = 0;
            lVar10 = 0;
            lVar11 = 1;
          }
          if (uVar4 != 0) {
            (*(code *)PTR_DAT_0415a198)(uVar8);
          }
        }
        if (*param_2 != -1) {
          func_0x01f4c770(param_2,&UNK_0067d667,3,lVar11,lVar10);
          if (uVar7 != 0) {
            (*(code *)PTR_DAT_0415a198)(lVar11);
          }
          goto joined_r0x01e7cdad;
        }
      }
      (*(code *)PTR_DAT_0415a200)(&UNK_04003f90);
      goto LAB_01e7cebc;
    }
  }
  func_0x01f48c40(&uStack_170,param_2,&UNK_0067d658,3);
  if (*(long *)(param_1 + 0x378) != 0) {
    (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x380));
  }
  *(ulong *)(param_1 + 0x388) = CONCAT71(uStack_15f,uStack_160);
  *(ulong *)(param_1 + 0x378) = uStack_170;
  *(ulong *)(param_1 + 0x380) = CONCAT71(uStack_167,uStack_168);
  if (*param_2 == -1) {
    (*(code *)PTR_DAT_0415a200)(&UNK_04003fa8);
LAB_01e7ce3b:
    (*(code *)PTR_DAT_0415a200)(&UNK_04003fc0);
LAB_01e7ce48:
    (*(code *)PTR_DAT_0415a200)(&UNK_04003fd8);
  }
  else {
    func_0x01f48c40(&uStack_170,param_2,&UNK_0067d65b,3);
    if (*(long *)(param_1 + 0x398) != 0) {
      (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3a0));
    }
    *(ulong *)(param_1 + 0x3a8) = CONCAT71(uStack_15f,uStack_160);
    *(ulong *)(param_1 + 0x398) = uStack_170;
    *(ulong *)(param_1 + 0x3a0) = CONCAT71(uStack_167,uStack_168);
    if (*param_2 == -1) goto LAB_01e7ce3b;
    func_0x01f48c40(&uStack_170,param_2,&UNK_0067d65e,3);
    if (*(long *)(param_1 + 0x3b8) != 0) {
      (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3c0));
    }
    *(ulong *)(param_1 + 0x3c8) = CONCAT71(uStack_15f,uStack_160);
    *(ulong *)(param_1 + 0x3b8) = uStack_170;
    *(ulong *)(param_1 + 0x3c0) = CONCAT71(uStack_167,uStack_168);
    if (*param_2 == -1) goto LAB_01e7ce48;
    func_0x01f48c40(&uStack_170,param_2,&UNK_0067d661,3);
    if (*(long *)(param_1 + 0x3d8) != 0) {
      (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x3e0));
    }
    *(ulong *)(param_1 + 1000) = CONCAT71(uStack_15f,uStack_160);
    *(ulong *)(param_1 + 0x3d8) = uStack_170;
    *(ulong *)(param_1 + 0x3e0) = CONCAT71(uStack_167,uStack_168);
    if (*param_2 != -1) {
      func_0x01f48c40(&uStack_170,param_2,&UNK_0067d664,3);
      uVar12 = uStack_170;
      lStack_178 = CONCAT71(uStack_167,uStack_168);
      if (CONCAT71(uStack_15f,uStack_160) != 0) {
        func_0x01e7e9b0(asStack_98,lStack_178,CONCAT71(uStack_15f,uStack_160),&UNK_00338c08,4);
        if (asStack_98[0] == 0) {
          if ((1 < ((uint)uStack_90 & 3) - 2) && ((uStack_90 & 3) != 0)) {
            (**(code **)(uStack_90 + 0x17))(uStack_90 - 1);
          }
        }
        else if (asStack_98[0] == 1) {
          if (uStack_90 - 1 < 0xfffffffffffffffe) {
            (*(code *)PTR_DAT_0415a198)(uStack_88);
          }
        }
        else if (asStack_98[0] == -1) {
          if (*(long *)(param_1 + 0x3f8) != 0) {
            (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0x400));
          }
          *(undefined8 *)(param_1 + 0x408) = uStack_80;
          *(ulong *)(param_1 + 0x3f8) = uStack_90;
          *(undefined8 *)(param_1 + 0x400) = uStack_88;
        }
      }
      if (*param_2 == -1) {
        (*(code *)PTR_DAT_0415a200)(&UNK_04004008);
        goto LAB_01e7cebc;
      }
      func_0x01f48c40(&uStack_170,param_2,&UNK_0067d667,3);
      uVar4 = uStack_170;
      uVar2 = CONCAT71(uStack_167,uStack_168);
      if (CONCAT71(uStack_15f,uStack_160) != 0) {
        func_0x01e7e9b0(&sStack_148,uVar2,CONCAT71(uStack_15f,uStack_160),&UNK_00338c08,4);
        if (sStack_148 == -1) {
          uStack_120 = uStack_140;
          uStack_108 = lStack_130 + lStack_138;
          lStack_110 = lStack_138;
          func_0x02175050(&uStack_170,&lStack_110);
          uVar7 = uStack_170;
          uStack_140 = uStack_120;
          if (uStack_170 != 0) {
            uStack_38 = uStack_157;
            uStack_48 = CONCAT17(uStack_160,uStack_167);
            uStack_40 = uStack_15f;
            uStack_39 = uStack_158;
            lVar11 = *(long *)(param_1 + 0x420);
            uVar9 = uStack_168;
            if ((lVar11 != 0) && (uVar8 = lVar11 * 8 & 0xfffffffffffffff0, lVar11 + uVar8 != -0x21))
            {
              lStack_118 = CONCAT71(lStack_118._1_7_,uStack_168);
              (*(code *)PTR_DAT_0415a198)((*(long *)(param_1 + 0x418) - uVar8) + -0x10);
              uVar9 = (undefined1)lStack_118;
            }
            *(ulong *)(param_1 + 0x418) = uVar7;
            *(undefined1 *)(param_1 + 0x420) = uVar9;
            *(undefined8 *)(param_1 + 0x421) = uStack_48;
            *(ulong *)(param_1 + 0x429) = CONCAT17(uStack_39,uStack_40);
            *(ulong *)(param_1 + 0x430) = CONCAT71(uStack_38,uStack_39);
            uStack_140 = uStack_120;
          }
joined_r0x01e7cb92:
          if (uStack_140 != 0) {
            (*(code *)PTR_DAT_0415a198)(lStack_138);
          }
        }
        else if (sStack_148 == 1) {
          if (uStack_140 != 0xffffffffffffffff) goto joined_r0x01e7cb92;
        }
        else if (((sStack_148 == 0) && (1 < ((uint)uStack_140 & 3) - 2)) && ((uStack_140 & 3) != 0))
        {
          (**(code **)(uStack_140 + 0x17))(uStack_140 - 1);
        }
      }
      if (uVar4 != 0) {
        (*(code *)PTR_DAT_0415a198)(uVar2);
      }
joined_r0x01e7cdad:
      if (uVar12 != 0) {
        (*(code *)PTR_DAT_0415a198)(lStack_178);
      }
      return;
    }
  }
  (*(code *)PTR_DAT_0415a200)(&UNK_04003ff0);
LAB_01e7cebc:
                    /* WARNING: Does not return */
  pcVar1 = (code *)invalidInstructionException();
  (*pcVar1)();
}

