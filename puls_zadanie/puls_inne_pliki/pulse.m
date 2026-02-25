% Ver.: 2025 fixed
close all; clear all; clc;

% Detekcja Matlab/Octave
isOctave = exist('OCTAVE_VERSION', 'builtin');

FileName = 'puls.csv';

%% 1. Import danych (Poprawiony dla formatu z tekstem)
% Sprawdzamy czy plik istnieje
if ~exist(FileName, 'file')
    error('Plik %s nie istnieje!', FileName);
end

% Uzywamy textscan zamiast csvread, bo dane zawieraja slowa "Light" i "Temp"
fid = fopen(FileName, 'r');
if fid == -1
    error('Nie mozna otworzyc pliku');
end
% Format: "Light: [liczba],Temp: [liczba]" -> ignorujemy tekst, bierzemy floaty (%f)
data = textscan(fid, 'Light: %f,Temp: %f'); 
fclose(fid);

str = sprintf('Odczytano %d probek z pliku: %s', length(data{1}), FileName);
disp(str);

% Zapis danych do zmiennych
Light = data{1};
Temp = data{2};

% Zabezpieczenie: jesli dane sa puste
if isempty(Light)
    error('Nie wczytano danych. Sprawdz format pliku csv.');
end

%% 2. Sygnal w funkcji czasu
Fs = 10; % Czestotliwosc probkowania (100ms z STM32 = 10Hz)
Time_s = (0:length(Light)-1) / Fs; % Poprawiony wektor czasu (start od 0)

%% 3. PSD - gestosc widmowa mocy
% Automatyczne dostosowanie okna do dlugosci danych
L = length(Light);

if L > 512
    nwind = 256;    % Dla dlugich nagran
    nfft = 1024;    % Wysoka rozdzielczosc FFT
else
    nwind = floor(L/2); % Dla krotkich fragmentow (jak ten wklejony)
    nfft = max(256, 2^nextpow2(L)); 
end

fprintf('Uzyte parametry: nwind=%d, nfft=%d\n', nwind, nfft);

beta = 10; % Okno Kaisera
window = kaiser(nwind, beta);

% Nakladanie sie okien (Overlap)
if isOctave
    overlap = 0.5; % Octave woli 0-1 (procentowo) w niektorych wersjach, ale integer tez dziala
    overlap_samples = floor(nwind * overlap);
else
    overlap_samples = floor(nwind * 0.5); % Matlab: liczba probek (50% okna)
end

% Obliczenie PSD
[Pxx, Fp] = pwelch(Light - mean(Light), window, overlap_samples, nfft, Fs); 
% UWAGA: Odjalem mean(Light) (skladowa stala), zeby pominac wielki "pik" na 0 Hz

PsdLight = 10*log10(Pxx);

%% 4. Wykresy
figure('position',[100 100 1200 800]);

% Wykres 1: Czas
subplot(3,1,1);
plot(Time_s, Light);
xlabel('Czas [s]'); ylabel('ADC Value'); 
grid on; title('Sygnal surowy (Light)');
xlim([0 max(Time_s)]);

% Wykres 2: PSD (Czestotliwosc)
subplot(3,1,2);
plot(Fp, PsdLight, 'b', 'LineWidth', 1.5);
xlabel('Czestotliwosc [Hz]'); ylabel('PSD [dB/Hz]'); 
grid on; title('Widmo sygnalu (PSD)');

% Wykres 3: PSD (BPM)
subplot(3,1,3);
BPM_Axis = Fp * 60;
plot(BPM_Axis, PsdLight, 'r', 'LineWidth', 1.5);
xlabel('Puls [BPM]'); ylabel('PSD [dB]'); 
grid on; title('Widmo w skali tetna (BPM)');
xlim([40 180]); % Ograniczamy widok do typowego tetna czlowieka

% Znajdz dominujace tetno (peak)
[maxVal, maxIdx] = max(PsdLight);
foundBPM = BPM_Axis(maxIdx);
fprintf('Wykryty puls: %.1f BPM\n', foundBPM);