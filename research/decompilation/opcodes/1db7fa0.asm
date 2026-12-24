01eb7fa0	MOV EAX,ESI
01eb7fa2	SHR EAX,0x12
01eb7fa5	AND EAX,0xf8
01eb7faa	MOV ECX,ESI
01eb7fac	SHR ECX,0xd
01eb7faf	AND ECX,0xf8
01eb7fb5	MOV RCX,qword ptr [RDI + RCX*0x1 + 0x48b80]
01eb7fbd	OR RCX,qword ptr [RDI + RAX*0x1 + 0x48b80]
01eb7fc5	SHR ESI,0x8
01eb7fc8	AND ESI,0xf8
01eb7fce	NOT RCX
01eb7fd1	MOV qword ptr [RDI + RSI*0x1 + 0x48b80],RCX
01eb7fd9	RET
