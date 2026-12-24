
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0212d8d0(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  uint uVar2;
  undefined1 (*pauVar3) [16];
  long lVar4;
  undefined1 auStack_18 [16];
  
  auStack_18._0_12_ = ZEXT812(0);
  auStack_18._12_4_ = 0;
  uVar2 = param_2 >> 0xb & 3;
  if (uVar2 - 2 < 2) {
    pauVar3 = &auStack_18;
    lVar4 = 0x46a0;
  }
  else if (uVar2 == 0) {
    pauVar3 = (undefined1 (*) [16])(param_1 + 0x4670);
    lVar4 = 0x4660;
  }
  else {
    pauVar3 = (undefined1 (*) [16])(param_1 + 0x4690);
    lVar4 = 0x4680;
  }
  auVar1 = vpacksswb_avx(*pauVar3,*(undefined1 (*) [16])(param_1 + lVar4));
  auVar1 = vpshufb_avx(auVar1,_DAT_00330940);
  *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) =
       (int)(short)((ushort)(SUB161(auVar1 >> 7,0) & 1) | (ushort)(SUB161(auVar1 >> 0xf,0) & 1) << 1
                    | (ushort)(SUB161(auVar1 >> 0x17,0) & 1) << 2 |
                    (ushort)(SUB161(auVar1 >> 0x1f,0) & 1) << 3 |
                    (ushort)(SUB161(auVar1 >> 0x27,0) & 1) << 4 |
                    (ushort)(SUB161(auVar1 >> 0x2f,0) & 1) << 5 |
                    (ushort)(SUB161(auVar1 >> 0x37,0) & 1) << 6 |
                    (ushort)(SUB161(auVar1 >> 0x3f,0) & 1) << 7 |
                    (ushort)(SUB161(auVar1 >> 0x47,0) & 1) << 8 |
                    (ushort)(SUB161(auVar1 >> 0x4f,0) & 1) << 9 |
                    (ushort)(SUB161(auVar1 >> 0x57,0) & 1) << 10 |
                    (ushort)(SUB161(auVar1 >> 0x5f,0) & 1) << 0xb |
                    (ushort)(SUB161(auVar1 >> 0x67,0) & 1) << 0xc |
                    (ushort)(SUB161(auVar1 >> 0x6f,0) & 1) << 0xd |
                    (ushort)(SUB161(auVar1 >> 0x77,0) & 1) << 0xe |
                   (ushort)(byte)(auVar1[0xf] >> 7) << 0xf);
  return;
}

