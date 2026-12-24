
ulong FUN_0227f6b0(long param_1,ushort param_2)

{
  undefined4 uVar1;
  code *pcVar2;
  ulong uVar3;
  
  if ((ulong)param_2 + 4 <= *(ulong *)(param_1 + 0x960)) {
    uVar1 = *(undefined4 *)(*(long *)(param_1 + 0x958) + (ulong)param_2);
    return (ulong)CONCAT13((char)uVar1,
                           CONCAT12((char)((uint)uVar1 >> 8),
                                    CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18)
                                            )));
  }
  (*(code *)PTR_DAT_0415a1e0)();
  pcVar2 = (code *)swi(3);
  uVar3 = (*pcVar2)();
  return uVar3;
}

