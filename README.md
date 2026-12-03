# Optymalizacja budżetu obywatelskiego Krakowa

Czy można wybrać projekty budżetu obywatelskiego tak, aby w ramach tej samej kwoty uzyskały łącznie więcej punktów? W tym repozytorium porównuję wyniki XIII edycji BO Krakowa z rozwiązaniami problemu plecakowego.

Analiza obejmuje 440 projektów: 73 ogólnomiejskie i 367 dzielnicowych. Każda z 19 pul jest rozpatrywana osobno.

## Wyniki

W puli ogólnomiejskiej, dysponując budżetem 10,8 mln zł, miasto wybrało 15 projektów z łącznym wynikiem **135 190 punktów**. Rozwiązanie maksymalizujące sumę punktów obejmuje 29 projektów, które otrzymały **153 843 punkty** — o **18 653 więcej (+13,80%)**.

Algorytm zachłanny odtworzył wybór miasta we wszystkich pulach. Programowanie dynamiczne dało wyższy wynik w 13 z 19 pul. Łącznie suma punktów wzrosła z 319 969 do 359 300 (+12,29%).

| Pula | Miasto | Optimum | Różnica |
|---|---:|---:|---:|
| Stare Miasto | 7 556 | 7 556 | 0,00% |
| Grzegórzki | 9 551 | 10 957 | +14,72% |
| Prądnik Czerwony | 11 486 | 12 085 | +5,22% |
| Prądnik Biały | 17 368 | 19 603 | +12,87% |
| Krowodrza | 9 808 | 10 871 | +10,84% |
| Bronowice | 8 098 | 8 567 | +5,79% |
| Zwierzyniec | 4 288 | 6 376 | +48,69% |
| Dębniki | 16 028 | 18 024 | +12,45% |
| Łagiewniki-Borek Fałęcki | 6 938 | 6 938 | 0,00% |
| Swoszowice | 6 649 | 6 649 | 0,00% |
| Podgórze Duchackie | 10 368 | 13 833 | +33,42% |
| Bieżanów-Prokocim | 17 143 | 17 930 | +4,59% |
| Podgórze | 12 648 | 15 698 | +24,11% |
| Czyżyny | 13 712 | 13 712 | 0,00% |
| Mistrzejowice | 11 109 | 11 109 | 0,00% |
| Bieńczyce | 4 924 | 4 924 | 0,00% |
| Wzgórza Krzesławickie | 8 906 | 9 563 | +7,38% |
| Nowa Huta | 8 199 | 11 062 | +34,92% |
| **Ogólnomiejska** | **135 190** | **153 843** | **+13,80%** |

Szczegółowe wyniki i listy wybranych projektów znajdują się w [results/porownanie.csv](results/porownanie.csv) i [results/projekty.csv](results/projekty.csv).

## Algorytmy

- **Zachłanny** — przegląda projekty według liczby punktów i wybiera każdy, który mieści się w pozostałym budżecie.
- **DP względem budżetu** — dla każdej kwoty wyznacza największą możliwą sumę punktów. Koszty zaokrągla w górę do pełnych złotych, a budżet w dół.
- **DP względem punktów** — dla każdej sumy punktów wyznacza minimalny koszt jej osiągnięcia. Przechowuje koszty w groszach i znajduje dokładne rozwiązanie problemu plecakowego.

Obie metody dynamiczne uzyskały w tych danych tę samą sumę punktów dla każdej puli. Złożoność czasowa DP względem budżetu wynosi O(nB), a DP względem punktów O(nS), gdzie *n* oznacza liczbę projektów, *B* budżet w złotych, a *S* sumę punktów wszystkich projektów w puli.

### Czas obliczeń

Przykładowy pomiar na procesorze Intel Core i5-12400F, dla jednego wątku:

| Metoda | Pula ogólnomiejska | Wszystkie pule łącznie |
|---|---:|---:|
| Zachłanna | 0,0017 ms | 0,021 ms |
| DP względem budżetu | 386 ms | 970 ms |
| DP względem punktów | 34 ms | 43 ms |

Czasy obejmują działanie algorytmu i odtworzenie listy projektów, bez wczytywania i zapisu plików. Są to pojedyncze pomiary; wyniki będą się różnić w zależności od komputera i obciążenia.

## Uruchomienie

Potrzebne są `make` i kompilator C++17, np. `g++`:

```sh
make test
make run
```

Program zapisuje porównanie i listy projektów w katalogu `results/`. Zapisuje tam również lokalny pomiar czasu w pliku `czasy.csv`. Nie wymaga bibliotek zewnętrznych ani połączenia z internetem.

## Założenia

Optymalizowana jest suma punktów, a nie liczba głosujących — jedna osoba mogła przyznać punkty kilku projektom. Większa suma punktów jest więc wynikiem przyjętej funkcji celu, która różni się od wyboru projektów według kolejności w rankingu.

Model zakłada niezależność projektów. Nie uwzględnia ewentualnych sprzeczności między nimi, ponieważ dane nie opisują takich zależności. Koszty są kosztorysami projektów.

## Źródła

- [Wyniki głosowania — projekty ogólnomiejskie](https://www.bip.krakow.pl/plik.php?mode=shw&new=t&wer=0&zid=721138)
- [Wyniki głosowania — projekty dzielnicowe](https://www.bip.krakow.pl/plik.php?mode=shw&new=t&wer=0&zid=721135)
- [Lista projektów zatwierdzonych do realizacji](https://www.bip.krakow.pl/zarzadzenia/2026/2400/X19UUF9fOTUxNDM=/2400-2026_zal.pdf)
- [Pule dzielnicowe](https://plikimpi.krakow.pl/zalacznik/546699) i [pula ogólnomiejska](https://budzet.krakow.pl/aktualnosci/307995,1909,komunikat,srodki_na_projekty_w_13__edycji_budzetu_obywatelskiego.html)
- [Regulamin budżetu obywatelskiego](https://www.bip.krakow.pl/_inc/rada/uchwaly/show_pdf.php?id=143334)
