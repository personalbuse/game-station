01eba610	MOV EAX,ESI
01eba612	SHR EAX,0x12
01eba615	AND EAX,0xf8
01eba61a	SHR ESI,0xd
01eba61d	AND ESI,0xf8
01eba623	MOV RDX,qword ptr [RDI + RSI*0x1 + 0x48b80]
01eba62b	MULX RAX,RCX,qword ptr [RDI + RAX*0x1 + 0x48b80]
01eba635	MOV qword ptr [RDI + 0x48da0],RCX
01eba63c	MOV qword ptr [RDI + 0x48da8],RAX
01eba643	ADD qword ptr [RDI + 0x4a920],0x7
01eba64b	RET
