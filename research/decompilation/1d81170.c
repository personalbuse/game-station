
ulong FUN_01e81170(long param_1,uint param_2,char param_3,undefined8 param_4,undefined8 param_5,
                  undefined8 param_6)

{
  undefined4 uVar1;
  code *pcVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar3 = 4;
  if ((byte)(param_3 - 4U) < 0xd) {
    uVar3 = (ulong)(byte)(&UNK_006843f8)[(byte)(param_3 - 4U)];
  }
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + uVar3;
  uVar4 = (ulong)(param_2 & 0x1fff);
  if (uVar4 < 0x1ffd) {
    uVar1 = *(undefined4 *)(param_1 + 0x1020 + uVar4);
    return (ulong)CONCAT13((char)uVar1,
                           CONCAT12((char)((uint)uVar1 >> 8),
                                    CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18)
                                            )));
  }
  (*(code *)PTR_DAT_0415a1e0)(uVar4,uVar4 + 4,0x2000,&UNK_040041d0,param_5,param_6,uVar3);
  pcVar2 = (code *)swi(3);
  uVar3 = (*pcVar2)();
  return uVar3;
}

