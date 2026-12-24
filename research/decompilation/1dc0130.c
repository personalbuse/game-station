
void FUN_01ec0130(void)

{
  code *pcVar1;
  
  (*(code *)PTR_DAT_0415a6f0)(&UNK_0068608a,0x17,&UNK_04005f00);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

