# Budżet obywatelski Krakowa 2026: analiza optymalizacyjna

Porównanie wyboru miasta, algorytmu zachłannego i dwóch algorytmów plecakowych dla 440 projektów XIII edycji BO Krakowa. Analiza obejmuje **19 niezależnych pul**: 18 dzielnicowych i jedną ogólnomiejską. Funkcją celu jest suma punktów projektów, a ograniczeniem — budżet danej puli.

## Uruchomienie

Potrzebne są `make` i kompilator C++17 (np. `g++`). W katalogu repozytorium:

```sh
make test
make run
```

Nie potrzeba bibliotek zewnętrznych ani dostępu do Internetu. `make test` sprawdza oba DP dla 200 deterministycznych przypadków przez przegląd wszystkich kombinacji oraz testuje zaokrąglanie groszy. `make run` kompiluje program z `-O3` i tworzy:

- `results/porownanie.csv` — punkty, koszty, liczby projektów, różnice względem miasta i zgodność zbioru projektów;
- `results/projekty.csv` — identyfikatory i szczegóły wszystkich projektów wybranych przez każdą metodę;
- `results/czasy.csv` — pomiary czasu w milisekundach, generowane lokalnie i pominięte w Git.

Wyniki wyboru są deterministyczne przy tych samych plikach wejściowych. Czasy są zależne od komputera i obciążenia. Wszystkie kwoty w wynikach podano w złotych z dwiema cyframi po kropce, a pola CSV rozdzielono średnikami. Tytuły pochodzą z otrzymanych CSV i miejscami są ucięte; do jednoznacznego wyszukania projektu służy jego numer.

## Wyniki

W puli ogólnomiejskiej, przy budżecie 10 800 000 zł, miasto wybrało 15 projektów za 10 765 100 zł, łącznie **135 190 punktów**. Oba DP znajdują po 29 projektów za 10 780 325 zł, łącznie **153 843 punkty**: to **18 653 punkty więcej (+13,80%)** w przyjętym modelu. Pełne listy są w `results/projekty.csv`.

Zachłanny wybór odtwarza listę miasta we wszystkich 19 pulach. DP poprawia sumę punktów w 13 z nich, a w pozostałych 6 wynik punktowy jest taki sam. Łącznie w 19 pulach wynik rośnie z 319 969 do 359 300 punktów, o 39 331 (+12,29%). Jest to suma punktów we wszystkich pulach, a nie liczba unikalnych osób ani nowych głosów.

| Pula | Miasto: punkty | DP: punkty | Zmiana | Zmiana % |
|---|---:|---:|---:|---:|
| Stare Miasto | 7 556 | 7 556 | +0 | 0.00% |
| Grzegórzki | 9 551 | 10 957 | +1 406 | 14.72% |
| Prądnik Czerwony | 11 486 | 12 085 | +599 | 5.22% |
| Prądnik Biały | 17 368 | 19 603 | +2 235 | 12.87% |
| Krowodrza | 9 808 | 10 871 | +1 063 | 10.84% |
| Bronowice | 8 098 | 8 567 | +469 | 5.79% |
| Zwierzyniec | 4 288 | 6 376 | +2 088 | 48.69% |
| Dębniki | 16 028 | 18 024 | +1 996 | 12.45% |
| Łagiewniki-Borek Fałęcki | 6 938 | 6 938 | +0 | 0.00% |
| Swoszowice | 6 649 | 6 649 | +0 | 0.00% |
| Podgórze Duchackie | 10 368 | 13 833 | +3 465 | 33.42% |
| Bieżanów-Prokocim | 17 143 | 17 930 | +787 | 4.59% |
| Podgórze | 12 648 | 15 698 | +3 050 | 24.11% |
| Czyżyny | 13 712 | 13 712 | +0 | 0.00% |
| Mistrzejowice | 11 109 | 11 109 | +0 | 0.00% |
| Bieńczyce | 4 924 | 4 924 | +0 | 0.00% |
| Wzgórza Krzesławickie | 8 906 | 9 563 | +657 | 7.38% |
| Nowa Huta | 8 199 | 11 062 | +2 863 | 34.92% |
| Ogólnomiejska | 135 190 | 153 843 | +18 653 | 13.80% |

### Przykładowy pomiar

Pojedynczy przebieg na Intel Core i5-12400F, Linux x86-64, GCC 16.2.1, jeden wątek (`-O3`):

| Metoda | Pula ogólnomiejska | Suma 19 pul |
|---|---:|---:|
| Zachłanna | 0,0017 ms | 0,021 ms |
| DP względem budżetu | 386 ms | 970 ms |
| DP względem punktów | 34 ms | 43 ms |

Mierzony jest czas samego algorytmu, w tym alokacji, sortowania tam, gdzie występuje, i odtworzenia wybranych projektów, bez wczytywania plików i zapisu wyników. Suma to suma oddzielnych pomiarów, nie czas całego programu. To pojedyncze pomiary poglądowe, nie stabilny benchmark; zwłaszcza wartości mikrosekundowe są podatne na szum. Nie znamy czasu wykonania miejskiego systemu, więc nie przypisujemy go wierszowi „miasto”.

## Metody i interpretacja

- **Miasto**: projekty oznaczone `tak` w otrzymanych CSV. Wszystkie te oznaczenia sprawdzamy względem `city_winners.txt`, zestawu 195 numerów z oficjalnej zatwierdzonej listy. Koszty do porównań pochodzą z CSV po zastosowaniu udokumentowanych korekt.
- **Zachłanna**: malejąco według punktów, wybór każdego projektu mieszczącego się w pozostałej kwocie. Przy równej punktacji zachowuje kolejność wejściową CSV. Oficjalny regulamin przewiduje w takim przypadku losowanie, więc przy innych danych nie musi to być wierna symulacja miasta. W tej edycji zestaw jest jednak identyczny z oficjalnym we wszystkich pulach.
- **DP względem budżetu**: `dp[b]` przechowuje maksymalną liczbę punktów dla pojemności `b` zł, aktualizacja następuje malejąco po `b`. Każdy koszt jest zaokrąglany **w górę** do pełnego złotego, a budżet w dół. Dzięki temu wynik zawsze mieści się w rzeczywistym budżecie, ale przy kosztach z groszami może utracić optymalność oryginalnego problemu. Dla kosztów całozłotowych jest dokładny. W tym zestawie tylko jeden projekt ma koszt z groszami, a wynik punktowy DP budżetowego zgadza się w każdej puli z dokładnym DP punktowym, co potwierdza jego optymalność punktową również tutaj.
- **DP względem punktów**: `dp[s]` to minimalny koszt w groszach osiągnięcia dokładnie `s` punktów. Po przejściu wszystkich projektów wybierane jest największe `s`, dla którego koszt nie przekracza budżetu. Jest dokładny dla podanego modelu i nie wymaga zaokrąglania kosztów. Przy równych punktach znajduje rozwiązanie o minimalnym koszcie; dalsze remisy zachowują poprzedni stan. Oba DP odtwarzają pełne listy decyzji. Przy wielu równoważnych rozwiązaniach mogą wskazać różne zestawy o tej samej sumie punktów.

Dla DP budżetowego złożoność wynosi O(nB), gdzie B to budżet w pełnych złotych: dla 73 projektów i 10 800 000 zł daje to górne oszacowanie 788 400 000 aktualizacji. Dla DP punktowego złożoność to O(nS), gdzie S to suma punktów wszystkich kandydatów danej puli; w danych ogólnomiejskich S = 263 603. Jeśli przyjąć 48 298 głosujących i najwyżej 6 punktów na osobę, górne ograniczenie 289 788 daje 21 154 524 aktualizacje. Implementacja ogranicza pętlę punktową do sumy punktów rozpatrzonych projektów, a budżetową zaczyna od kosztu projektu, więc liczba faktycznych aktualizacji jest mniejsza. Pamięć to odpowiednio O(B + nB bitów) i O(S + nS bitów), ponieważ do odtworzenia rozwiązania przechowywana jest jedna decyzja na projekt i stan. Dla puli ogólnomiejskiej DP budżetowe potrzebuje około 135 MiB na tablicę wartości i decyzje.

## Zakres wniosków

Optymalność dotyczy **konkretnie maksymalizacji sumy punktów** przy założeniu niezależności projektów i podanych kosztów. To inna funkcja celu niż wybór projektów kolejno według rankingu, opisany w § 24 regulaminu. Punkty są ważonym poparciem, nie liczbą osób; jedna osoba może poprzeć kilka projektów. Więcej punktów nie dowodzi większego zadowolenia mieszkańców ani błędu miasta w stosowaniu obowiązujących zasad.

Regulamin przewiduje także wykluczanie projektów sprzecznych lub kolidujących. CSV nie zawierają danych o takich zależnościach, dlatego model ich nie uwzględnia i nie dowodzi, że każdą proponowaną kombinację dałoby się zrealizować zgodnie ze wszystkimi regułami. Puli nie łączymy w jeden budżet. Wynik opiera się na kosztorysach, nie na końcowych kosztach realizacji. Większa liczba tańszych projektów w rozwiązaniu DP jest konsekwencją wybranej funkcji celu.

## Dane, korekty i źródła

Otrzymane 19 plików są w `bo_krakow_2026/`; nie są modyfikowane. Weryfikacja z oficjalnymi wykazami wykazała 27 błędnie odczytanych kosztów — głównie cyfry z tytułów przyłączone do kwoty lub zgubioną część kwoty. Na przykład `BO.D4.16/26` ma w CSV 107 354 000 zł zamiast 354 000 zł, a `BO.OM.132/26` 600 zł zamiast 701 600 zł. Bez korekt niektóre zestawy zwycięzców pozornie przekraczają budżet. Plik `data/korekty_kosztow.csv` zawiera identyfikator, wartość pierwotną i wartość z BIP; program sprawdza zgodność wartości pierwotnych przed zastosowaniem korekt. Dane z ogólnomiejskiej tabeli kontrolnej są dodatkowo w `data/ogolnomiejskie_bip_kontrola.csv`. W punktach nie znaleziono różnic; dane dzielnicowe sprawdzono dla wszystkich 367 projektów, ogólnomiejskie dla wszystkich 73. Numery zwycięzców w `city_winners.txt` sprawdzono względem CSV.

- [Wyniki głosowania — projekty ogólnomiejskie, BIP](https://www.bip.krakow.pl/plik.php?mode=shw&new=t&wer=0&zid=721138)
- [Wyniki głosowania — projekty dzielnicowe, BIP](https://www.bip.krakow.pl/plik.php?mode=shw&new=t&wer=0&zid=721135)
- [Zatwierdzona lista zadań do realizacji, załącznik do zarządzenia 2400/2026](https://www.bip.krakow.pl/zarzadzenia/2026/2400/X19UUF9fOTUxNDM=/2400-2026_zal.pdf)
- [Oficjalne pule dzielnicowe](https://plikimpi.krakow.pl/zalacznik/546699) i [pula ogólnomiejska](https://budzet.krakow.pl/aktualnosci/307995,1909,komunikat,srodki_na_projekty_w_13__edycji_budzetu_obywatelskiego.html); wartości używane przez program zapisano w `data/budzety.csv`.
- [Regulamin BO Krakowa, § 24 ust. 3–8](https://www.bip.krakow.pl/_inc/rada/uchwaly/show_pdf.php?id=143334).
