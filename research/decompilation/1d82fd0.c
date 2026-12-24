
ulong FUN_01e82fd0(long param_1,ulong param_2,char param_3)

{
  code *pcVar1;
  ulong uVar2;
  
  *(ulong *)(param_1 + 0x4a920) =
       (ulong)(param_3 != '\b') * 0x10 + *(long *)(param_1 + 0x4a920) + 0x10;
  uVar2 = param_2 >> 2;
  if (SBORROW1('\0',(char)uVar2)) {
    return 0;
  }
  if (((uint)uVar2 & 0xff) == 3) {
    return (ulong)(*(uint *)(param_1 + 0x4b5dc) ^ 0xc0c0c0c0);
  }
  uVar2 = uVar2 & 0xff;
  if ((uint)uVar2 < 10) {
    return (ulong)*(uint *)(param_1 + (ulong)((uint)(param_2 >> 0xd) & 3) * 0x28 + 0xa78 + uVar2 * 4
                           );
  }
  (*(code *)PTR_DAT_0415a238)(uVar2,10,&UNK_04004398);
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

