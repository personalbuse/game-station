01eb6eb0	MOV EAX,ESI
01eb6eb2	SHR EAX,0x12
01eb6eb5	AND EAX,0xf8
01eb6eba	MOV ECX,ESI
01eb6ebc	SHR ECX,0xd
01eb6ebf	AND ECX,0xf8
01eb6ec5	MOV RCX,qword ptr [RDI + RCX*0x1 + 0x48b80]
01eb6ecd	SHR ESI,0x8
01eb6ed0	AND ESI,0xf8
01eb6ed6	OR RCX,qword ptr [RDI + RAX*0x1 + 0x48b80]
01eb6ede	MOV qword ptr [RDI + RSI*0x1 + 0x48b80],RCX
01eb6ee6	RET
