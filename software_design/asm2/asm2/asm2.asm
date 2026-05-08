.586                      
.MODEL flat, stdcall      
includelib kernel32.lib   
includelib User32.lib   

ExitProcess PROTO : DWORD
MessageBoxA PROTO: DWORD, :DWORD, :DWORD, :DWORD

.stack 4096

.CONST

.DATA
MB_OK EQU 0
STR1 DB "—Ћќ∆≈Ќ»≈ ƒ¬”’ „»—≈Ћ",0
STR2 DB "–≈«”Ћ№“ј“ —Ћќ∆≈Ќ»я = ", 0
HW DD ?
char_c db "’", 0

.CODE

main PROC
START:
     MOV ax,2 ;перемещает значение 2 в регистр ax
     ADD ax,7 ;прибавл€ет значение 7 к регистру ax
     ADD ax,30h;прибавл€ет значение 30h (48 в дес€тичной системе) к регистру ax
     MOV ebx, LENGTHOF STR2-1;перемещает длину строки STR2 минус 1 в регистр ebx
     MOV [STR2 + ebx], al;сохран€ет значение регистра al в пам€ти по адресу STR2 + ebx

     INVOKE MessageBoxA, HW, OFFSET STR2, OFFSET STR1, MB_OK
     push 0
     call ExitProcess

main ENDP
end main

;ml asm2.asm
;ml /c /coff asm2.asm 
;/c Ч выполнить только ассемблирование (не компоновку).
;/Zd Ч добавить отладочную информацию.
;/coff Ч сгенерировать объектный файл в формате COFF (используетс€ компоновщиком Visual Studio).

