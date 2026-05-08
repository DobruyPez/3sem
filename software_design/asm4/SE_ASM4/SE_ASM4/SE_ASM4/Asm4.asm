.586
.model flat,stdcall
includelib kernel32.lib

ExitProcess PROTO : DWORD
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD

.stack 4096
.const
.data

MB_OK	EQU 0 

STR1	DB "Дрозд Станислав Викторович 2 курс 9 группа", 0
HW		DD ? 


; Тип данных: char_arr
chaArr BYTE 68h, 65h, 6ch, 6ch, 6fh, 
; Тип данных: bool
bool BYTE 1
.code
.main PROC

    ; Загрузка и проверка значений
    mov ax, chaArr
    mov ebx, bool
    ; Здесь можно добавить дополнительный функционал



	push 0
	CALL ExitProcess 

main ENDP
end main  
