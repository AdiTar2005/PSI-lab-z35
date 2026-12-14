# Sprawozdanie wstępne
## Cel projektu
Celem projektu jest zaprojektowanie, a następnie zaimplementowanie szyfrowanego protokołu opartego na protokole TCP w języku C

### Wymagania projektowe
Protokół powinien umożliwiać:
- Komunikację serwera z wieloma klientami jednocześnie (liczba klientów powinna być wskazywana przez użytkownika protokołu)
- Szyfrowaną wymianę wiadomości między serwerem, a klientami
- Zakończenie komunikacji na żądanie serwera lub klienta

Serwer przy braku aktywności ze strony klienta powinien po pewnym czasie zrywać z nim połączenie. Powinien on uprzednio wysyłać do niego wiadomość SerwerHello z informacją po jakim czasie połączenie zostanie zerwane.

### Decyzje projektowe
Projekt dopuszcza pewną dowolność i nie wszystko jest doprecyzowane. Przy projektowaniu protokołu podjęliśmy następujące decyzje:
- Maksymalny okres bezczynności klienta przed zakończeniem komunikacji przez serwer wynosi 5 min
- Wiadomość SerwerHello jest wysyłana 1 min przed faktycznym zakończeniem połączenia przez serwer z uwagi na bezczynność klienta


## Stuktura wiadomości


## Komunikacja klient-serwer


## Wykorzystane algorytmy

### Szyfrowanie wiadomości

### Wymiana kluczy

## Mechanizmy integralności i autentyczności

## Scenariusze testów

