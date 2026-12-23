; ==========================================================
; lang.inc - 16-bit Real Mode Macro Language for NASM / QEMU
; ==========================================================

; === 1. الشاشة والطباعة ===
%macro CLS 0
    mov ah, 0x06
    mov al, 0x00
    mov bh, 0x07
    mov cx, 0x0000
    mov dx, 0x184F
    int 0x10
%endmacro

%macro COLOR 2
    mov ah, 0x06
    mov al, 0x00
    mov bh, ((%1 & 0x0F) << 4) | (%2 & 0x0F)
    mov cx, 0x0000
    mov dx, 0x184F
    int 0x10
%endmacro

%macro AT 2
    mov ah, 0x02
    mov bh, 0x00
    mov dh, %1
    mov dl, %2
    int 0x10
%endmacro

%macro WHERE 0
    mov ah, 0x03
    mov bh, 0x00
    int 0x10
%endmacro

%macro NL 0
    mov ah, 0x0E
    mov al, 0x0D
    int 0x10
    mov al, 0x0A
    int 0x10
%endmacro

%macro PRINT 1+
    jmp %%after
%%txt: db %1, 0x00
%%after:
    mov si, %%txt
    call _rt_print
%endmacro

%macro PRINTLN 1+
    PRINT %1
    NL
%endmacro

%macro PRINTVAR 1
    mov si, %1
    call _rt_print
%endmacro

%macro PRINTNUM 1
    mov ax, %1
    call _rt_print_uint
%endmacro

%macro CONCAT 3
    mov si, %1
    mov di, %3
    call _rt_strcpy
    mov si, %2
    call _rt_strcat
%endmacro

%macro CHAR 3
    mov ah, 0x09
    mov al, %1
    mov bh, 0x00
    mov bl, %3
    mov cx, %2
    int 0x10
%endmacro

%macro SCROLL 1
    mov ah, 0x06
    mov al, %1
    mov bh, 0x07
    mov cx, 0x0000
    mov dx, 0x184F
    int 0x10
%endmacro

%macro CURSOR 1
    mov ah, 0x01
    mov cx, %1
    int 0x10
%endmacro

; === 2. الكيبورد والإدخال ===
%macro WAITKEY 0
    mov ah, 0x00
    int 0x16
%endmacro

%macro HASKEY 0
    mov ah, 0x01
    int 0x16
%endmacro

%macro KEYMOD 0
    mov ah, 0x02
    int 0x16
%endmacro

%macro READLINE 1
    mov di, %1
    call _rt_readline
%endmacro

%macro INPUT 2
    PRINT %1
    mov di, %2
    call _rt_readline
    NL
%endmacro

%macro ONKEY 2
    cmp al, %1
    je %2
%endmacro

%macro FLUSHKEYS 0
    call _rt_flushkeys
%endmacro

%macro BEEP 0
    mov ah, 0x0E
    mov al, 0x07
    int 0x10
%endmacro

; === 3. المتغيرات والحساب والمصفوفات ===
%macro BYTE 2
    %1: db %2
%endmacro

%macro WORD 2
    %1: dw %2
%endmacro

%macro STR 2+
    %1: db %2, 0x00
%endmacro

%macro ARRAY 2
    %1: times %2 dw 0
%endmacro

%macro ARRSET 3
    mov bx, %2
    shl bx, 1
    mov word [%1 + bx], %3
%endmacro

%macro ARRGET 3
    mov bx, %2
    shl bx, 1
    mov %3, word [%1 + bx]
%endmacro

%macro SET 2
    mov %1, %2
%endmacro

%macro ADDV 2
    add %1, %2
%endmacro

%macro SUBV 2
    sub %1, %2
%endmacro

%macro INC 1
    inc %1
%endmacro

%macro DEC 1
    dec %1
%endmacro

%macro MUL 1
    mul %1
%endmacro

%macro DIV 1
    xor dx, dx
    div %1
%endmacro

; === 4. المنطق والبتات ===
%macro AND 2
    and %1, %2
%endmacro

%macro OR 2
    or %1, %2
%endmacro

%macro XOR 2
    xor %1, %2
%endmacro

%macro NOT 1
    not %1
%endmacro

%macro SHL 2
    shl %1, %2
%endmacro

%macro SHR 2
    shr %1, %2
%endmacro

; === 5. الشروط والحلقات والدوال ===
%macro LABEL 1
    %1:
%endmacro

%macro JUMP 1
    jmp %1
%endmacro

%macro IFEQ 3
    cmp %1, %2
    je %3
%endmacro

%macro IFNE 3
    cmp %1, %2
    jne %3
%endmacro

%macro IFGT 3
    cmp %1, %2
    ja %3
%endmacro

%macro IFLT 3
    cmp %1, %2
    jb %3
%endmacro

%macro IF_EQ 2
    cmp %1, %2
    jne %%skip
    %push ifblk
    %define %$endlabel %%skip
%endmacro

%macro IF_NE 2
    cmp %1, %2
    je %%skip
    %push ifblk
    %define %$endlabel %%skip
%endmacro

%macro ENDIF 0
%$endlabel:
    %pop
%endmacro

%macro LOOP 2
    mov cx, %1
%%lp:
    call %2
    loop %%lp
%endmacro

%macro FOR 2
    mov cx, %2
    %push forblk
    %define %$idx %1
    %define %$top %%for_top
    mov word [%1], 0
%%for_top:
    push cx
%endmacro

%macro ENDFOR 0
    pop cx
    inc word [%$idx]
    loop %$top
    %pop
%endmacro

%macro WHILE_NE 2
    %push whileblk
    %define %$wtop %%w_top
    %define %$wend %%w_end
%%w_top:
    cmp %1, %2
    je %%w_end
%endmacro

%macro ENDWHILE 0
    jmp %$wtop
%$wend:
    %pop
%endmacro

%macro DEF 1
    %1:
%endmacro

%macro ENDDEF 0
    ret
%endmacro

%macro CALLFN 1
    call %1
%endmacro

; === 6. الإقلاع والعتاد والذاكرة ===
%macro BOOT16 0
    [bits 16]
    [org 0x7c00]
%endmacro

%macro SAVE 1
    push %1
%endmacro

%macro LOAD 1
    pop %1
%endmacro

%macro POKE 2
    mov bx, %1
    mov byte [bx], %2
%endmacro

%macro PEEK 2
    mov bx, %1
    mov %2, byte [bx]
%endmacro

%macro INB 2
    mov dx, %1
    in al, dx
    mov %2, al
%endmacro

%macro OUTB 2
    mov dx, %1
    mov al, %2
    out dx, al
%endmacro

%macro DISKREAD 3
    mov ah, 0x02
    mov al, %2
    mov ch, 0x00
    mov cl, %1
    mov dh, 0x00
    mov bx, %3
    int 0x13
%endmacro

%macro HALT 0
    cli
    hlt
    jmp $-1
%endmacro

%macro REBOOT 0
    jmp 0xFFFF:0x0000
%endmacro

%macro PADBOOT 0
_rt_print:
    mov ah, 0x0E
.next:
    lodsb
    cmp al, 0x00
    je .done
    int 0x10
    jmp .next
.done:
    ret

_rt_print_uint:
    xor cx, cx
    mov bx, 10
.div_lp:
    xor dx, dx
    div bx
    push dx
    inc cx
    test ax, ax
    jnz .div_lp
    mov ah, 0x0E
.out_lp:
    pop dx
    add dl, '0'
    mov al, dl
    int 0x10
    loop .out_lp
    ret

_rt_strcpy:
.cp:
    lodsb
    stosb
    test al, al
    jnz .cp
    dec di
    ret

_rt_strcat:
.cat:
    lodsb
    stosb
    test al, al
    jnz .cat
    ret

_rt_readline:
.rl:
    mov ah, 0x00
    int 0x16
    cmp al, 0x0D
    je .end
    stosb
    mov ah, 0x0E
    int 0x10
    jmp .rl
.end:
    mov byte [di], 0x00
    ret

_rt_flushkeys:
.fk:
    mov ah, 0x01
    int 0x16
    jz .empty
    mov ah, 0x00
    int 0x16
    jmp .fk
.empty:
    ret

    times 510 - ($ - $$) db 0
    dw 0xAA55
%endmacro