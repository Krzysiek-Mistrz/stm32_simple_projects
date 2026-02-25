hejo r1 potrzebuje zebys zrobil program do mrugania dioda z okresem 1sek czyli przez 0.5sek zapalona i przez 0.5 sek zgaszona. masz wykorzystac do tego przerwania. kod ma byc w assemblerze na 8051 i ma mrugac dioda: P0.0. dane zegara: 65535 -> 0.131070


------------------------ przerw tim 0


ORG 0
LJMP START

ORG 0Bh
TIMER0_ISR:
    CLR TR0           ; Zatrzymaj timer
    MOV TH0, #03Ch
    MOV TL0, #0B0h
    SETB TR0          ; Uruchom timer ponownie
    
    INC R0
    MOV A, R0
    CJNE A, #10, KONIEC  ; skocz jezeli ! od 10 tak by znowu przerwalo po 50ms i tak 10 razy
    
    CPL P1.0
    MOV R0, #0

KONIEC:
    RETI              ; Powrót z przerwania

START:
    MOV TMOD, #01h
    MOV TH0, #03Ch
    MOV TL0, #0B0h
    MOV R0, #0
    SETB ET0
    SETB EA
    SETB TR0

MAIN_LOOP:
    SJMP MAIN_LOOP

END


---------------------------------- tim 0


ORG 0

START:
    MOV TMOD, #01h ; Ustaw Timer 0 w tryb 16-bitowy
    MOV P1, #0FFh

MAIN_LOOP:
    MOV R0, #10  ; 10 * 50 ms = 500 ms
    CPL P1.0

DELAY_500MS:
    MOV TH0, #03Ch  ; zaczyna od 15536 i liczy do 65536
    MOV TL0, #0B0h

    SETB TR0  ; Uruchom timer

WAIT:
    JNB TF0, WAIT
    CLR TR0	; Zatrzymaj timer
    CLR TF0	; Wyczysc flage przepelnienia
    DJNZ R0, DELAY_500MS ; Powtórz 10 razy

    SJMP MAIN_LOOP

END


---------------------------- 7 seg


ORG 0
LJMP START

ORG 0Bh
TIMER0_ISR:
    CLR TR0           ; Zatrzymaj timer
    MOV TH0, #03Ch
    MOV TL0, #0B0h
    SETB TR0
    
    INC R0
    MOV A, R0
    CJNE A, #10, KONIEC
    
    MOV R0, #0
    INC R1
    MOV A, R1
    CJNE A, #10, WYSWIETL  ; Jezeli nie 10, wyswietl
    MOV R1, #0

WYSWIETL:
    MOV A, R1
    CALL GET_7SEG     ; Pobierz kod 7-segmentowy
    MOV P0, A

KONIEC:
    RETI

GET_7SEG:
    INC A             ; Dodaj 1 bo RET zajmuje 1 bajt
    MOVC A, @A+PC     ; Pobierz kod z tablicy po adres ret + i gdzie i to kolejne elementy tablicy
    RET
    DB 0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90

START:
    MOV TMOD, #01h
    MOV TH0, #03Ch
    MOV TL0, #0B0h
    MOV R0, #0
    MOV R1, #0
    
    MOV A, R1
    CALL GET_7SEG
    MOV P0, A
    
    SETB ET0
    SETB EA
    SETB TR0

MAIN_LOOP:
    SJMP MAIN_LOOP

END
