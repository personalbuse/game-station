01eba060	MOV EAX,ESI
01eba062	SHR EAX,0xd
01eba065	AND EAX,0xf8
01eba06a	MOV RCX,qword ptr [RDI + RAX*0x1 + 0x48b80]
01eba072	SHR ESI,0x12
01eba075	AND ESI,0xf8
01eba07b	MOV RAX,qword ptr [RDI + RSI*0x1 + 0x48b80]
01eba083	TEST RCX,RCX
01eba086	JZ 0x01eba0b6
01eba088	MOV RDX,RAX
01eba08b	OR RDX,RCX
01eba08e	SHR RDX,0x20
01eba092	JZ 0x01eba0d4
01eba094	XOR EDX,EDX
01eba096	DIV RCX
01eba099	MOV RCX,RAX
01eba09c	MOV RAX,RDX
01eba09f	MOV qword ptr [RDI + 0x48da0],RCX
01eba0a6	MOV qword ptr [RDI + 0x48da8],RAX
01eba0ad	ADD qword ptr [RDI + 0x4a920],0x44
01eba0b5	RET
01eba0b6	MOV RCX,-0x1
01eba0bd	MOV qword ptr [RDI + 0x48da0],RCX
01eba0c4	MOV qword ptr [RDI + 0x48da8],RAX
01eba0cb	ADD qword ptr [RDI + 0x4a920],0x44
01eba0d3	RET
01eba0d4	XOR EDX,EDX
01eba0d6	DIV ECX
01eba0d8	MOV ECX,EAX
01eba0da	MOV EAX,EDX
01eba0dc	MOV qword ptr [RDI + 0x48da0],RCX
01eba0e3	MOV qword ptr [RDI + 0x48da8],RAX
01eba0ea	ADD qword ptr [RDI + 0x4a920],0x44
01eba0f2	RET
