.intel_syntax noprefix

# GNU Assembler, Windows x86-64 / MinGW-w64.
# Для assembler по заданию разрешена одна готовая английская строка.
.section .rdata
message:
    .asciz "Hello to 304 from Korzhov Daniil Kirillovich, number 10, group 103!"

.text
.globl main
.extern puts
main:
    sub rsp, 40
    lea rcx, [rip + message]
    call puts
    xor eax, eax
    add rsp, 40
    ret
