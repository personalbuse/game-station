
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0212c340(long param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  long lVar4;
  byte bVar5;
  byte bVar6;
  uint uVar7;
  ulong uVar8;
  byte bVar9;
  undefined1 auVar10 [16];
  undefined1 uStack_9;
  ulong uVar3;
  
  bVar6 = (byte)(param_2 >> 7);
  bVar5 = bVar6 & 0xf;
  uVar2 = param_2 >> 7 & 0xf;
  uVar3 = (ulong)uVar2;
  uVar7 = 8;
  if (bVar5 < 8) {
    uVar7 = uVar2;
  }
  if (bVar5 < (byte)((char)uVar7 + 8U)) {
    iVar1 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
    bVar6 = ((byte)iVar1 & 7) - bVar6;
    uVar7 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + iVar1 & 0xfffffff8
    ;
    bVar9 = bVar6 + 4 & 0xf;
    bVar5 = bVar6 + 0xc & 0xf;
    auVar10 = vpinsrb_avx(ZEXT116(*(byte *)(param_1 + 0x1020 + (ulong)((bVar5 ^ 8) + uVar7 & 0xfff))
                                 ),(uint)*(byte *)(param_1 + 0x1020 +
                                                  (ulong)(uVar7 + (bVar6 & 0xf) & 0xfff)),2);
    auVar10 = vpinsrb_avx(auVar10,(uint)*(byte *)(param_1 + 0x1020 +
                                                 (ulong)((bVar9 ^ 8) + uVar7 & 0xfff)),4);
    auVar10 = vpinsrb_avx(auVar10,(uint)*(byte *)(param_1 + 0x1020 +
                                                 (ulong)((bVar6 & 0xf ^ 8) + uVar7 & 0xfff)),6);
    auVar10 = vpinsrb_avx(auVar10,(uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar7 + bVar5 & 0xfff))
                          ,8);
    auVar10 = vpinsrb_avx(auVar10,(uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar7 + bVar9 & 0xfff))
                          ,10);
    auVar10 = vpsllw_avx(auVar10,7);
    vpshufb_avx(auVar10,_DAT_003324c0);
    uVar8 = 8;
    if (uVar3 < 8) {
      uVar8 = uVar3;
    }
    lVar4 = -uVar3;
    do {
      *(undefined1 *)((ulong)(param_2 >> 0xc & 0x1f0) + param_1 + 0x386f + lVar4) =
           (&uStack_9)[lVar4];
      lVar4 = lVar4 + -1;
    } while (-8 - uVar8 != lVar4);
  }
  return;
}

