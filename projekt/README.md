# Sprawozdanie wstępne
## Cel projektu
Celem projektu jest zaprojektowanie, a następnie zaimplementowanie szyfrowanego protokołu opartego na protokole TCP w języku C.

### Wymagania projektowe
Protokół powinien umożliwiać:
- Komunikację serwera z wieloma klientami jednocześnie (liczba klientów powinna być wskazywana przez użytkownika protokołu, który jest serwerem), w przypadku osiągnięcia limitu klientów następni będą odrzucani, aż do zwolnienia się miejsca
- Szyfrowaną wymianę wiadomości między serwerem a klientami
- Zakończenie komunikacji na żądanie serwera lub klienta

Serwer przy braku aktywności ze strony klienta powinien po pewnym czasie zrywać z nim połączenie. Powinien on uprzednio wysyłać do niego wiadomość ServerHello z informacją po jakim czasie połączenie zostanie zerwane.

To zawsze klient inicjuje połączenie z serwerem.

### Decyzje projektowe
Projekt dopuszcza pewną dowolność i nie wszystko jest doprecyzowane. Przy projektowaniu protokołu podjęliśmy następujące decyzje:
- Maksymalny okres bezczynności klienta przed zakończeniem komunikacji przez serwer wynosi 5 min, licznik jest resetowany poprzez przesłanie dowolnej wiadomości do serwera przez klienta lub ClientHello 
- Wiadomość ServerHello jest wysyłana 1 min przed faktycznym zakończeniem połączenia przez serwer z uwagi na bezczynność klienta


## Struktura wiadomości
W ramach komunikacji klient-serwer istnieją 4 typy komunikatów. Każda wiadomość rozpoczyna się nagłówkiem składającym się z pola **typu** (1B) oraz pola **długości** (4B, big-endian), określającego liczbę bajtów następujących po tym polu. Wiadomości o nieznanym typie są odrzucane.

Dalsza część wiadomości zależy od etapu komunikacji.

**Handshake (ClientHello 0x01, ServerHello 0x02)** - wiadomości nie są szyfrowane ani uwierzytelniane, ponieważ klucze sesji nie zostały jeszcze ustalone:

| Typ | Długość | A lub B |
|---|---|---|
| 1B | 4B | 4B |

**Po handshake-u (wiadomość z danymi 0x00, ServerHello-przypomnienie 0x03, EndSession 0x04):**

| Typ | Długość | Szyfrogram | HMAC |
|---|---|---|---|
| 1B | 4B | zmienna | 32B |

HMAC obliczany jest ze wszystkich poprzedzających go pól. Zaszyfrowana zawartość wiadomości zależy od jej typu:
- **0x00** - treść wiadomości,
- **0x03** - czas pozostały do rozłączenia w sekundach (2B),
- **0x04** - brak (pusta zawartość).

### Wiadomość z danymi

Typ **0x00** oznacza wiadomość zawierającą dane, którą może wysłać dowolna ze stron. Taką wiadomość można przesłać dopiero po poprawnej inicjalizacji połączenia. Bez inicjalizacji lub po zakończeniu połączenia wiadomości tego typu są odrzucane.

### ClientHello
Typ **0x01**
Komunikat ten wysyłany jest jako chęć inicjalizacji połączenia z serwerem.


### ServerHello
Typ **0x02**/**0x03**
Komunikat ten wysyłany jest jako odpowiedź serwera na chęć inicjalizacji połączenia ze strony klienta lub jako informacja dla klienta o zakończeniu połączenia w przypadku dalszej bezczynności.

Komunikat ten dla połączonego klienta stanowi przypomnienie natomiast dla klienta chcącego dopiero nawiązać połączenie stanowi odpowiedź pozwalającą otrzymać wartość publiczną serwera B i wyznaczyć wspólny klucz. O rodzaju komunikatu ServerHello informuje wartość pola typu: **0x02** dla potwierdzenia inicjalizacji, **0x03** dla ostrzeżenia o bezczynności.

### EndSession
Typ **0x04**
Komunikat ten wysyłany jest jako chęć zakończenia połączenia. Może być on wysyłany przez dowolną ze stron.


## Komunikacja klient-serwer


## Wykorzystane algorytmy

### Szyfrowanie wiadomości
Wiadomości szyfrowane są algorytmem AES-128 w trybie CTR. Jako algorytm symetryczny AES zapewnia bezpieczną kryptograficznie komunikację, a jednocześnie znacznie większą prędkość szyfrowania i deszyfrowania niż algorytmy asymetryczne.

Kluczem są pierwsze 16 bajtów skrótu SHA-256 wspólnego sekretu uzyskanego z wymiany Diffie-Hellmana. Wartość początkowa licznika tworzona jest z kierunku komunikacji (klient→serwer lub serwer→klient) oraz numeru kolejnej szyfrowanej wiadomości w danym kierunku. Obie strony prowadzą te liczniki niezależnie, więc nie są one przesyłane w wiadomości. Liczniki są zerowane przy każdym nawiązaniu sesji.

### Wymiana kluczy
Do wymiany kluczy posłuży algorytm Diffie-Hellmana.

## Mechanizmy integralności i autentyczności
Do zapewnienia autentyczności wykorzystany zostanie algorytm HMAC w połączeniu z funkcją skrótu SHA-256.

Klucz poddany operacji XOR z ipad (0x36) doklejony zostaje przed właściwą wiadomością, a następnie całość jest hashowana.

Następnie klucz poddany operacji XOR z opad (0x5c) doklejany jest przed wartością uzyskaną z kroku poprzedniego, a następnie tak uzyskana wartość jest ponownie hashowana. W ten sposób uzyskiwany jest HMAC, który następnie dołączany jest do właściwej wiadomości.

## Scenariusze testów
W trakcie realizacji projektu zostaną wykonane następujące testy:
- Testy integralności i autentyczności wiadomości - sprawdzenie, czy wiadomość da się podmienić lub podrobić jej autentyczność
- Testy wydajnościowe - sprawdzające wydajność zrealizowanego rozwiązania np. max. liczba klientów, którą może obsłużyć serwer, max. przesył itp.
- Testy jednostkowe - sprawdzające poszczególne funkcje rozwiązania
- Testy sprawdzające faktyczne zamknięcie połączenia w przypadku braku aktywności ze strony klienta
