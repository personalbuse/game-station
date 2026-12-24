
void FUN_0205e7e0(long param_1,uint param_2)

{
  if (*(char *)(param_1 + 0x46ec) != '\x03') {
    *(undefined1 *)(param_1 + 0x46ec) = 1;
    *(undefined4 *)(param_1 + 0x46e8) =
         *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  }
  return;
}

