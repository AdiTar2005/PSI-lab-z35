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

Przy wysłaniu tego komunikatu przy pełnym serwerze klient nie uzyska odpowiedzi - serwer zignoruje takie zapytanie. 

Przy wysłaniu ClientHello w trakcie sesji serwer po odebraniu takiego komunikatu odświeża licznik zakończenia połączenia z uwagi na bezczynność klienta. 


### ServerHello
Typ **0x02**/**0x03**
Komunikat ten wysyłany jest jako odpowiedź serwera na chęć inicjalizacji połączenia ze strony klienta lub jako informacja dla klienta o zakończeniu połączenia w przypadku dalszej bezczynności.

Komunikat ten dla połączonego klienta stanowi przypomnienie natomiast dla klienta chcącego dopiero nawiązać połączenie stanowi odpowiedź pozwalającą otrzymać wartość publiczną serwera B i wyznaczyć wspólny klucz. O rodzaju komunikatu ServerHello informuje wartość pola typu: **0x02** dla potwierdzenia inicjalizacji, **0x03** dla ostrzeżenia o bezczynności.

### EndSession
Typ **0x04**
Komunikat ten wysyłany jest jako chęć zakończenia połączenia. Może być on wysyłany przez dowolną ze stron.


## Komunikacja klient-serwer

### Przykładowy scenariusz
Parametry: g = 3, p = 19, a = 6 (klient), b = 13 (serwer).

| Krok | Wiadomość (hex) | Opis |
|---|---|---|
| 1. K→S ClientHello | `01 00000004 00000007` | A = 3⁶ mod 19 = 7 |
| 2. S→K ServerHello | `02 00000004 0000000E` | B = 3¹³ mod 19 = 14 |
| 3. Klucz | – | s = 14⁶ mod 19 = 7¹³ mod 19 = 7; K = SHA-256(`00000007`)[0..15] = `1561ade0621c5acf44b780521f95a1e0` |
| 4. K→S Dane | `00 00000023 ab58bf ccd02231…2622c49d` | „Hej” zaszyfrowane AES-CTR, następnie HMAC (encrypt-then-MAC) |
| 5. S→K ServerHello-przypomnienie | `03 00000022 ee83 d17fd8fd…29e05c70` | po 4 min bezczynności, 60 s do rozłączenia |
| 6. K→S EndSession | `04 00000020 b30043e2…86ed7972` | brak treści, tylko HMAC; obie strony zamykają połączenie |

Odbiorca najpierw weryfikuje HMAC, a dopiero potem odszyfrowuje wiadomość. Wiadomości z niepoprawnym HMAC są odrzucane.


## Wykorzystane algorytmy

### Szyfrowanie wiadomości
Wiadomości szyfrowane są algorytmem AES-128 w trybie CTR. Jako algorytm symetryczny AES zapewnia bezpieczną kryptograficznie komunikację, a jednocześnie znacznie większą prędkość szyfrowania i deszyfrowania niż algorytmy asymetryczne.

Kluczem są pierwsze 16 bajtów skrótu SHA-256 wspólnego sekretu uzyskanego z wymiany Diffie-Hellmana. Wartość początkowa licznika tworzona jest z kierunku komunikacji (klient→serwer lub serwer→klient) oraz numeru kolejnej szyfrowanej wiadomości w danym kierunku. Obie strony prowadzą te liczniki niezależnie, więc nie są one przesyłane w wiadomości. Liczniki są zerowane przy każdym nawiązaniu sesji.

AES szyfruje 16-bajtowe bloki licznika, a uzyskany strumień klucza jest XOR-owany z treścią wiadomości. Blok licznika (16B, liczby w zapisie big-endian) ma następujący układ:

| Kierunek | Numer wiadomości | Numer bloku w wiadomości |
|---|---|---|
| 1B | 7B | 8B |

- **Kierunek** - 0x00 dla klient→serwer, 0x01 dla serwer→klient,
- **Numer wiadomości** - numer kolejnej szyfrowanej wiadomości w danym kierunku, od 0,
- **Numer bloku w wiadomości** - numer kolejnego 16-bajtowego bloku w obrębie wiadomości, od 0.

Dzięki rozdzieleniu pól wartość licznika nigdy się nie powtarza, ani między kierunkami, ani między kolejnymi wiadomościami. Przykładowo trzeci blok (nr 2) drugiej wiadomości (nr 1) wysłanej przez serwer ma postać:

```
01 | 00 00 00 00 00 00 01 | 00 00 00 00 00 00 00 02
```

### Wymiana kluczy
Do wymiany kluczy posłuży algorytm Diffie-Hellmana.

Generator (g) i moduł (p) **NIE** są wartościami bezpiecznymi z kryptograficznego punktu widzenia, a stanowią jedynie demonstrację tego jak działają zabezpieczenia w algorytmie Diffie-Hellmana. Dobrane przez nas wartości to:

$$g = 3$$

$$p = 19$$

W rzeczywistym przypadku należałoby znacznie zwiększyć wartość p, np. zgodnie z https://www.rfc-editor.org/info/rfc3526/#section-3.


## Mechanizmy integralności i autentyczności
Do zapewnienia autentyczności wykorzystany zostanie algorytm HMAC w połączeniu z funkcją skrótu SHA-256.

Kluczem HMAC jest ten sam klucz, który służy do szyfrowania AES, tj. pierwsze 16 bajtów skrótu SHA-256 wspólnego sekretu uzyskanego z wymiany Diffie-Hellmana.

Klucz poddany operacji XOR z ipad (0x36) doklejony zostaje przed właściwą wiadomością, a następnie całość jest hashowana.

Następnie klucz poddany operacji XOR z opad (0x5c) doklejany jest przed wartością uzyskaną z kroku poprzedniego, a następnie tak uzyskana wartość jest ponownie hashowana. W ten sposób uzyskiwany jest HMAC, który następnie dołączany jest do właściwej wiadomości.

HMAC liczony jest z zaszyfrowanej wiadomości.

## Scenariusze testów
Zakłócenia i opóźnienia wprowadzane będą w sieci dockerowej narzędziem `tc netem`, a modyfikacje wiadomości przez proxy TCP między klientem a serwerem.

- **Poprawny przebieg** - przechwycenie sesji w Wiresharku i ręczne odszyfrowanie wiadomości zapisanym kluczem
- **Modyfikacja w locie** - zmiana bajtu szyfrogramu, nagłówka lub HMAC; wiadomość powinna zostać odrzucona
- **Zakłócenia sieciowe** - utrata, uszkodzenie i duplikacja pakietów (5-30%); TCP powinien zapewnić poprawne dostarczenie
- **Opóźnienia klient→serwer** - opóźnienie ruchu (100 ms-5 s), także wiadomość docierająca po upływie limitu bezczynności (powinna zostać odrzucona)
- **Bezczynność** - przypomnienie po 4 min i rozłączenie po 5 min
- **Limit klientów** - klient ponad limit nie otrzymuje ServerHello, dopóki nie zwolni się miejsce
- **Testy wydajnościowe** - maksymalna liczba klientów i przepustowość
- **Testy jednostkowe** - poszczególne funkcje, z wartościami referencyjnymi z powyższego scenariusza
