# Assembly++ (`assemblypp.inc`)

A 16-bit Real Mode macro language for **NASM** and **QEMU** that lets you build bootable operating systems with clean, readable commands instead of raw BIOS numbers and hex codes.

## Requirements

- NASM (Netwide Assembler)
- QEMU (`qemu-system-x86_64` or `qemu-system-i386`)

## Quick Start

1. Place `assemblypp.inc` and your source file (for example, `beta.asm`) in the same folder.
2. Assemble into a raw bootable binary:

```sh
nasm -f bin beta.asm -o beta.bin
```

3. Run in QEMU:

```sh
qemu-system-x86_64 -drive format=raw,file=beta.bin
```

## Example (`beta.asm`)

```nasm
%include "assemblypp.inc"

BOOT16
COLOR 0x1, 0xF
AT 1, 0
PRINTLN "-----(MyOS)-----"

INPUT "Name: ", username
INPUT "Password: ", password

PRINTVAR username
NL
PRINTVAR password
NL

HALT

STR username, "                                "
STR password, "                                "

PADBOOT
```

---

## Complete Syntax Reference

### 1. Screen & Printing

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `CLS` | `0` | Clears the full 80x25 text screen using default attribute `0x07`. |
| `COLOR bg, fg` | `2` | Clears the screen and sets background (`bg`, 4-bit) and foreground (`fg`, 4-bit) colors. |
| `AT row, col` | `2` | Moves the text cursor on page `0` to `row` (`dh`) and `col` (`dl`). |
| `WHERE` | `0` | Reads the current cursor position on page `0` via BIOS `int 0x10` (`ah = 0x03`). |
| `NL` | `0` | Prints a newline (`CR` + `LF`). |
| `PRINT text...` | `1+` | Defines a null-terminated string inline and prints it via `_rt_print`. |
| `PRINTLN text...` | `1+` | Calls `PRINT` followed by `NL`. |
| `PRINTVAR label` | `1` | Prints the null-terminated string stored at `label` via `_rt_print`. |
| `PRINTNUM value` | `1` | Loads `value` into `ax` and prints it as an unsigned decimal integer via `_rt_print_uint`. |
| `CONCAT src1, src2, dest` | `3` | Copies `src1` into `dest` and appends `src2` using `_rt_strcpy` and `_rt_strcat`. |
| `CHAR ch, count, attr` | `3` | Prints character `ch` `count` times at the cursor with color attribute `attr`. |
| `SCROLL lines` | `1` | Scrolls the full screen upward by `lines` rows with attribute `0x07`. |
| `CURSOR shape` | `1` | Sets the hardware cursor shape (`cx`) via BIOS `int 0x10` (`ah = 0x01`). |

### 2. Keyboard & Input

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `WAITKEY` | `0` | Waits for a keypress (`int 0x16`, `ah = 0x00`); returns ASCII in `al`. |
| `HASKEY` | `0` | Checks whether a key is waiting in the keyboard buffer (`int 0x16`, `ah = 0x01`). |
| `KEYMOD` | `0` | Reads modifier key flags (Shift, Ctrl, Alt) via `int 0x16` (`ah = 0x02`). |
| `READLINE dest` | `1` | Reads a line into buffer `dest` until Enter (`0x0D`) using `_rt_readline`. |
| `INPUT prompt, dest` | `2` | Prints `prompt`, reads a line into `dest` via `_rt_readline`, and emits `NL`. |
| `ONKEY key, target` | `2` | Compares `al` against `key` and jumps to `target` if equal. |
| `FLUSHKEYS` | `0` | Clears all pending keys from the keyboard buffer via `_rt_flushkeys`. |
| `BEEP` | `0` | Outputs the ASCII bell character (`0x07`) via BIOS teletype. |

### 3. Variables, Math & Arrays

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `BYTE name, value` | `2` | Defines an 8-bit byte variable (`name: db value`). |
| `WORD name, value` | `2` | Defines a 16-bit word variable (`name: dw value`). |
| `STR name, data...` | `2+` | Defines a null-terminated string buffer (`name: db data, 0x00`). |
| `ARRAY name, count` | `2` | Allocates an array of `count` zero-initialized 16-bit words. |
| `ARRSET name, index, value` | `3` | Stores 16-bit `value` at word element `index` of array `name`. |
| `ARRGET name, index, dest` | `3` | Loads 16-bit word element `index` of array `name` into `dest`. |
| `SET dest, src` | `2` | Copies `src` into `dest` (`mov dest, src`). |
| `ADDV dest, src` | `2` | Adds `src` to `dest` (`add dest, src`). |
| `SUBV dest, src` | `2` | Subtracts `src` from `dest` (`sub dest, src`). |
| `INC dest` | `1` | Increments `dest` by 1. |
| `DEC dest` | `1` | Decrements `dest` by 1. |
| `MUL src` | `1` | Unsigned multiply (`mul src`). |
| `DIV src` | `1` | Clears `dx` and performs unsigned divide (`div src`). |

### 4. Logic & Bitwise Operations

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `AND dest, src` | `2` | Bitwise AND (`and dest, src`). |
| `OR dest, src` | `2` | Bitwise OR (`or dest, src`). |
| `XOR dest, src` | `2` | Bitwise XOR (`xor dest, src`). |
| `NOT dest` | `1` | Bitwise NOT (`not dest`). |
| `SHL dest, count` | `2` | Logical shift left (`shl dest, count`). |
| `SHR dest, count` | `2` | Logical shift right (`shr dest, count`). |

### 5. Conditions, Loops & Functions

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `LABEL name` | `1` | Declares a label (`name:`). |
| `JUMP target` | `1` | Unconditional jump (`jmp target`). |
| `IFEQ a, b, target` | `3` | Compares `a` and `b`; jumps to `target` if equal (`je`). |
| `IFNE a, b, target` | `3` | Compares `a` and `b`; jumps to `target` if not equal (`jne`). |
| `IFGT a, b, target` | `3` | Unsigned comparison; jumps to `target` if `a > b` (`ja`). |
| `IFLT a, b, target` | `3` | Unsigned comparison; jumps to `target` if `a < b` (`jb`). |
| `IF_EQ a, b` | `2` | Opens a block executed only when `a == b`; close with `ENDIF`. |
| `IF_NE a, b` | `2` | Opens a block executed only when `a != b`; close with `ENDIF`. |
| `ENDIF` | `0` | Closes an `IF_EQ` or `IF_NE` block. |
| `LOOP count, fn` | `2` | Calls `fn` `count` times using `cx`. |
| `FOR var, count` | `2` | Initializes word `[var]` to `0` and loops `count` times; close with `ENDFOR`. |
| `ENDFOR` | `0` | Increments the loop index variable and continues the `FOR` loop. |
| `WHILE_NE a, b` | `2` | Repeats the block while `a != b`; close with `ENDWHILE`. |
| `ENDWHILE` | `0` | Jumps back to re-check the `WHILE_NE` condition. |
| `DEF name` | `1` | Starts a subroutine (`name:`). |
| `ENDDEF` | `0` | Returns from a subroutine (`ret`). |
| `CALLFN name` | `1` | Calls subroutine `name` (`call name`). |

### 6. Boot, Hardware & Memory

| Macro | Arguments | Description |
| :--- | :--- | :--- |
| `BOOT16` | `0` | Sets `[bits 16]` and `[org 0x7c00]` at the top of the boot sector. |
| `SAVE reg` | `1` | Pushes `reg` onto the stack (`push reg`). |
| `LOAD reg` | `1` | Pops the top stack word into `reg` (`pop reg`). |
| `POKE addr, value` | `2` | Writes byte `value` to memory address `addr`. |
| `PEEK addr, dest` | `2` | Reads a byte from memory address `addr` into `dest`. |
| `INB port, dest` | `2` | Reads a byte from I/O `port` (`dx`) into `dest`. |
| `OUTB port, value` | `2` | Writes byte `value` to I/O `port` (`dx`). |
| `DISKREAD sector, count, buffer` | `3` | Reads `count` sectors starting at `sector` (cylinder `0`, head `0`) into `buffer` via `int 0x13` (`ah = 0x02`). |
| `HALT` | `0` | Disables interrupts and halts the CPU (`cli`, `hlt`, `jmp $-1`). |
| `REBOOT` | `0` | Performs a far jump to `0xFFFF:0x0000` to reboot the machine. |
| `PADBOOT` | `0` | Emits runtime helpers (`_rt_print`, `_rt_print_uint`, `_rt_strcpy`, `_rt_strcat`, `_rt_readline`, `_rt_flushkeys`), pads to 510 bytes, and appends boot signature `0xAA55`. |
