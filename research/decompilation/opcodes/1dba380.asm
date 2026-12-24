01eba380	MOVSX RAX,SI
01eba384	SHR ESI,0x12
01eba387	AND ESI,0xf8
01eba38d	CMP qword ptr [RDI + RSI*0x1 + 0x48b80],RAX
01eba395	JNC 0x01eba436
01eba39b	MOVZX ECX,byte ptr [RDI + 0x4a941]
01eba3a2	SHL ECX,0x8
01eba3a5	LEA RAX,[RCX + 0x34]
01eba3a9	MOV qword ptr [RDI + 0x4a940],RAX
01eba3b0	MOV RAX,qword ptr [RDI + 0x4a938]
01eba3b7	TEST AL,0x2
01eba3b9	JNZ 0x01eba3fb
01eba3bb	MOV RDX,qword ptr [RDI + 0x48d90]
01eba3c2	MOV qword ptr [RDI + 0x4a948],RDX
01eba3c9	MOVZX ESI,byte ptr [RDI + 0x48d88]
01eba3d0	CMP ESI,0x8
01eba3d3	JA 0x01eba3fb
01eba3d5	MOV R8D,0x118
01eba3db	BT R8D,ESI
01eba3df	JNC 0x01eba3fb
01eba3e1	MOV ESI,0x80000034
01eba3e6	OR RCX,RSI
01eba3e9	MOV qword ptr [RDI + 0x4a940],RCX
01eba3f0	ADD RDX,-0x4
01eba3f4	MOV qword ptr [RDI + 0x4a948],RDX
01eba3fb	MOV RCX,RAX
01eba3fe	OR RCX,0x2
01eba402	MOV qword ptr [RDI + 0x4a938],RCX
01eba409	TEST EAX,0x400000
01eba40e	MOV RAX,-0x7ffffe80
01eba415	MOV RCX,-0x403ffc80
01eba41c	CMOVZ RCX,RAX
01eba420	MOV qword ptr [RDI + 0x48d90],RCX
01eba427	MOV byte ptr [RDI + 0x48d88],0x6
01eba42e	ADD qword ptr [RDI + 0x4a920],0x2
01eba436	RET
