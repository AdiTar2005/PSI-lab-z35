# AGENTS.md

Mini TLS nad TCP w C. **Protokół i wymagania opisuje [README.md](README.md)**: przeczytaj przed zmianami; przy rozbieżności z kodem obowiązuje README.

## Budowanie i uruchamianie

```bash
cc -Wall -Wextra -Werror main.c */*.c -o a.out   # bez ostrzeżeń; argumenty: readConfig() w helper.c
./compile_n_run.bash [port]   # kompiluje, otwiera serwer w nowym terminalu (konsole/alacritty), czeka aż nasłuchuje, otwiera klienta
```

## Pliki

- `main.c` - pętla `poll()`, obsługa komend, SIGINT
- `server/` - nasłuchiwanie, tablica klientów, odbiór i wysyłanie
- `client/` - połączenie z serwerem, odbiór i wysyłanie
- `protocol/` - typy wiadomości (`enum MessageType`), kodowanie, dekodowanie
- `helper/` - komendy, argumenty, wczytywanie linii

## Jak to działa

- Jeden wątek, pętla `poll()`; czekanie na dane od użytkownika blokuje też sieć.
- `fds`: `[0]` stdin, `[1]` gniazdo serwera, od `[2]` klienci (tylko na serwerze).
- ID klienta jest stałe, indeks w `fds` nie (usuwanie przenosi ostatniego klienta). `fds` i `clientIds` zmieniaj razem.
- Nowa komenda: `helper.h`, `helper.c`, `main.c`.

## Zasady

- Najprostsze rozwiązanie, **bez zabezpieczeń spoza README** (wymóg prowadzącego).
