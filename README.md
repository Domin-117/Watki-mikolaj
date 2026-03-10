Problem Mikołaja, reniferów i skrzatów

Opis

Plik miki.c implementuje prostą symulację współpracy trzech typów wątków:
-Mikołaj — jeden wątek koordynujący; czeka na sygnał od reniferów lub skrzatów.
-Renifery — grupa wątków; gdy wszystkich RENIFERY_MAX reniferów czeka, budzą Mikołaja.
-Skrzaty — grupa wątków; gdy przynajmniej SKRZATY_POZIOM skrzatów czeka, budzą Mikołaja.

Mechanika i synchronizacja

- Synchronizacja oparta jest na mutexie (pthread_mutex_t) i warunkach (pthread_cond_t).
- Zmienna czekajace_renifery liczy ile reniferów czeka.
- Zmienna czekajace_skrzaty liczy ile skrzatów czeka.
- Mikołaj usypia na cond_mikolaj dopóki nie zostanie obudzony przez spełnienie jednego z warunków.
- Gdy czekajace_renifery == RENIFERY_MAX, Mikołaj obsługuje renifery (broadcast na cond_renifery).
- Gdy czekajace_skrzaty >= SKRZATY_POZIOM, Mikołaj obsługuje skrzaty (broadcast na cond_skrzaty).

Główne stałe i zmienne

- RENIFERY_MAX — liczba reniferów potrzebna do obudzenia Mikołaja.
- SKRZATY_POZIOM — próg skrzatów wymagający interwencji.
- SKRZATY_MAX — maksymalna liczba wątków-skrzatów.
- mtx — mutex chroniący dostęp do liczników i stanów.
- cond_mikolaj, cond_renifery, cond_skrzaty — zmienne warunkowe używane do komunikacji.

Uruchamianie
```
make
./miki.out
```

Zatrzymanie

Przerwij program: Ctrl+C