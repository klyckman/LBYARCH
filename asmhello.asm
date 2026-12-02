section .data
	msg db "Hello World!", 0

section .text
bits 64
default rel

extern printf
global asmhello

asmhello:
	sub rsp, 8*5
	lea rcx, [msg]
	call printf 
	add rsp, 8*5

	ret