# STM32 and 8051 Programming Tasks

Zbior projektow edukacyjnych i zadan laboratoryjnych realizowanych na mikrokontrolerze STM32F411RE (rodzina Nucleo) oraz niskopoziomowych programow w assemblerze dla architektury 8051.

## Spis zawartosci

### Projekty STM32 (C / HAL)
Projekty stworzone w srodowisku STM32CubeIDE z wykorzystaniem biblioteki HAL.

*   a2d_wyswietlanie - Odczyt napiecia z przetwornika ADC i dynamiczne wyswietlanie wartosci na 4-cyfrowym wyswietlaczu 7-segmentowym.
*   SPI - Komunikacja z akcelerometrem LIS35DE przez magistrale SPI. Program odczytuje przyspieszenie w trzech osiach (X, Y, Z), przelicza je na jednostke g i przesyla wyniki przez UART.
*   serial - Zaawansowana obsluga portu szeregowego UART z wykorzystaniem mechanizmu DMA (Direct Memory Access). Obsluguje efektywne odbieranie i wysylanie ramek danych.
*   puls_zadanie - Projekt dedykowany pomiarowi pulsu. Wykorzystuje ADC z DMA do probkowania sygnalu analogowego, wyswietla wynik lokalnie oraz przesyla dane diagnostyczne do PC.
*   timer_7_seg - Implementacja zegara/stopera. Wykorzystuje timery sprzetowe do odmierzania czasu (minuty/sekundy) oraz do multipleksowania wyswietlacza.
*   miganie_diodami - Klasyczny projekt Blinky demonstrujacy podstawowa konfiguracje GPIO i opoznien.
*   timer_podstawowy - Demonstracja dzialania timerow w trybie przerwan.
*   counter_zmodyfikowany - Licznik zdarzen z dodatkowa logika sterowania.

### Projekty Assembler (8051)
Znajduja sie w folderze assembler/ i dotycza klasycznej architektury 8051.

*   Mruganie dioda - Sterowanie pinem P0.0 z wykorzystaniem przerwan Timera 0 (odliczanie cykli dla uzyskania okresu 1s).
*   Licznik 7-segmentowy - Program wyswietlajacy cyfry na wyswietlaczu z uzyciem tablicy kodow znakow i instrukcji MOVC.

## Wykorzystane technologie
*   Mikrokontrolery: STM32F411RETX (Cortex-M4), Intel 8051.
*   Interfejsy: SPI, UART (z DMA), ADC, I2C.
*   Peryferia: Akcelerometr LIS35DE, Wyswietlacze 7-segmentowe, Timery sprzetowe.
*   Narzedzia: STM32CubeIDE, STM32CubeMX, Assembler 8051.

## Uruchomienie
1. Dla STM32: Zaimportuj wybrany folder do STM32CubeIDE jako istniejacy projekt. Skonfiguruj programator (ST-Link) i wgraj kod na plytke Nucleo-F411RE.
2. Dla 8051: Pliki .asm moga byc skompilowane dowolnym asemblerem standardu 8051 (np. Keil lub symulatory online).

---
Projekt przygotowany w celach edukacyjnych.
