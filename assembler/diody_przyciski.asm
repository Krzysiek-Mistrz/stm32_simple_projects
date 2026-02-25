------------------------- miganie diodami 1


ORG 0000H
LJMP MAIN

ORG 0030H
MAIN:
    MOV P1, #0FFH
    
MULTI_BLINK:
    CPL P1.0
    ACALL DELAY
    
    CPL P1.1
    ACALL DELAY
    
    CPL P1.2
    ACALL DELAY

    CPL P1.3
    ACALL DELAY

    CPL P1.4
    ACALL DELAY

    CPL P1.5
    ACALL DELAY

    CPL P1.6
    ACALL DELAY

    CPL P1.7
    ACALL DELAY
    
    SJMP MULTI_BLINK

DELAY:
    MOV R0, #200
    D1: 
    MOV R1, #200
    DJNZ R1, $
    DJNZ R0, D1
    RET

END


------------------------ obs PC rejestru


;CALL_SUBROUTINE:
;    CALL SUB1      ; Absolute call - PC changes to SUB1 address
;    JMP MAIN
    
; Subroutine 1
;SUB1:
;    MOV R0, #01H	; przykladowe instrukcje
;    MOV R1, #02H	; przykladowe instrukcje
;    CALL SUB2      ; Long call - PC changes to SUB2 
;    RET             ; Return - PC goes back to caller
    
; Subroutine 2    
;SUB2:
;   MOV R2, #03H
;    MOV R3, #04H
;    RET


------------------------ wciskanie przycisku


ORG 0000H
LJMP MAIN

ORG 0030H
MAIN:
    MOV P1, #0FFH
    MOV P2, #0FFH   
    SETB P3.2

MAIN_LOOP:
    JNB P3.2, TURN_ON_LED
    SETB P2.0    
    SJMP CONTINUE

TURN_ON_LED:
    CLR P2.0

CONTINUE:
    SJMP MAIN_LOOP

END


-------------------- reg check SP i PC


; SP and PC reg check    
;CALL_SUBROUTINE:
;    CALL SUB1      ; Absolute call - PC changes to SUB1 address
;    JMP MAIN
    
; Subroutine 1
;SUB1:
;    MOV R0, #01H	; przykladowe instrukcje
;    MOV R1, #02H	; przykladowe instrukcje
;    CALL SUB2      ; Long call - PC changes to SUB2 
;    RET             ; Return - PC goes back to caller
    
; Subroutine 2    
;SUB2:
;   MOV R2, #03H
;    MOV R3, #04H
;    RET
