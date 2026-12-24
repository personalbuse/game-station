01eba100	MOV ECX,ESI
01eba102	SHR ECX,0x12
01eba105	AND ECX,0xf8
01eba10b	SHR ESI,0xd
01eba10e	AND ESI,0xf8
01eba114	MOV RAX,qword ptr [RDI + RSI*0x1 + 0x48b80]
01eba11c	IMUL qword ptr [RDI + RCX*0x1 + 0x48b80]
01eba124	MOV qword ptr [RDI + 0x48da0],RAX
01eba12b	MOV qword ptr [RDI + 0x48da8],RDX
01eba132	ADD qword ptr [RDI + 0x4a920],0x7
01eba13a	RET
