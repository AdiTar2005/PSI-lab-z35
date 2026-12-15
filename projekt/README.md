# Sprawozdanie wstępne
## Cel projektu
Celem projektu jest zaprojektowanie, a następnie zaimplementowanie szyfrowanego protokołu opartego na protokole TCP w języku C

### Wymagania projektowe
Protokół powinien umożliwiać:
- Komunikację serwera z wieloma klientami jednocześnie (liczba klientów powinna być wskazywana przez użytkownika protokołu)
- Szyfrowaną wymianę wiadomości między serwerem, a klientami
- Zakończenie komunikacji na żądanie serwera lub klienta

Serwer przy braku aktywności ze strony klienta powinien po pewnym czasie zrywać z nim połączenie. Powinien on uprzednio wysyłać do niego wiadomość ServerHello z informacją po jakim czasie połączenie zostanie zerwane.

To zawsze klient inicjuje połączenie z serwerem.

### Decyzje projektowe
Projekt dopuszcza pewną dowolność i nie wszystko jest doprecyzowane. Przy projektowaniu protokołu podjęliśmy następujące decyzje:
- Maksymalny okres bezczynności klienta przed zakończeniem komunikacji przez serwer wynosi 5 min
- Wiadomość ServerHello jest wysyłana 1 min przed faktycznym zakończeniem połączenia przez serwer z uwagi na bezczynność klienta


## Stuktura wiadomości
W ramach komunikacji klient-serwer istnieją 3 specjalne komunikaty. Każdy z nich zawiera informacje o porcie źródła i docelowym.

### ServerHello
Komunikat ten wysyłany jest jako odpowiedź serwera na chęć inicjalizacji połączenia ze strony klienta.

### ClientHello
Komunikat ten wysyłany jest jako chęć inicjalizacji połączenia z serwerem.

### EndSession
Komunikat ten wysyłany jest jako chęć zakończenia połączenia. Może być on wysyłany przez dowolną ze stron.

## Komunikacja klient-serwer


## Wykorzystane algorytmy

### Szyfrowanie wiadomości
Wiadomości będą szyfrowane i deszyfrowane za pomocą AES z kluczem 128-bitowym co z jednej strony pozwoli na bezpieczną kryptograficznie komunikację, a z drugiej umożliwi względnie dużą prędkość szyfrowania i deszyfrowania z uwagi na symetryczność algorytmu. 

### Wymiana kluczy
Do wymiany kluczy posłuży algorytm Diffie-Hellmana.

## Mechanizmy integralności i autentyczności
Do zapewnienia autentyczności wykorzystana wykorzystanie algorytm HMAC w połączeniu z funkcją skrótu SHA-256.

Klucz zmieszany z ipad doklejony zostaje przed właściwą wiadomością, a następnie całość jest hashowana.

Następnie klucz zmieszany z opad doklejany jest przed wartością uzyskaną z kroku poprzedniego, a następnie tak uzyskana wartość jest ponownie hashowana. W ten sposób uzyskiwany jest HMAC, który następnie dołączany jest do właściwej wiadomości.

## Scenariusze testów
W trakcie realizacji projektu zostaną wykonane następujące testy:
- Testy integralności i autentyczności wiadomości - sprawdzenie, czy wiadomość da się podmienić lub podrobić jej autentyczność
- Testy wydajnościowe - sprawdzające wydajność zreazliowanego rozwiązania np. max. liczba klientów, którą może obsłużyć serwer, max. przesył itp.
- Testy jednostkowe - sprawdzające poszczególne funkcje rozwiązania
- Testy sprawdzające faktyczne zamknięcie połączenia w przypadku braku aktywności ze strony klienta
