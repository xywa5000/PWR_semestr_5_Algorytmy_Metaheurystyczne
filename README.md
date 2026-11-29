# PWR - Algorytmy Metaheurystyczne (TSP)

Projekt zrealizowany w ramach kursu **Algorytmy Metaheurystyczne** na **Politechnice Wrocławskiej** (Wydział Informatyki i Telekomunikacji, kierunek: *Informatyka Algorytmiczna*, semestr zimowy 2023/2024).

Projekt dotyczy heurystycznego i metaheurystycznego rozwiązywania **problemu komiwojażera (Traveling Salesperson Problem - TSP)** w 2-wymiarowej przestrzeni euklidesowej. Kod został zrefaktoryzowany do nowoczesnego standardu **C++20** z modularną architekturą, systemem budowania CMake, testami jednostkowymi oraz zintegrowanym środowiskiem analityczno-benchmarkowym w **Pythonie** (`pandas`, `matplotlib`).

---

## Spis treści
- [Opis list laboratoryjnych](#opis-list-laboratoryjnych)
  - [Lista 0: Minimalne Drzewo Rozpinające (MST) i 2-aproksymacja](#lista-0-minimalne-drzewo-rozpinające-mst-i-2-aproksymacja)
  - [Lista 1: Przeszukiwanie Lokalne (Local Search 2-opt)](#lista-1-przeszukiwanie-lokalne-local-search-2-opt)
  - [Lista 2: Metaheurystyki Trajektorii (Simulated Annealing i Tabu Search)](#lista-2-metaheurystyki-trajektorii-simulated-annealing-i-tabu-search)
  - [Lista 3: Metaheurystyki Populacyjne (Algorytm Genetyczny i Model Wyspowy)](#lista-3-metaheurystyki-populacyjne-algorytm-genetyczny-i-model-wyspowy)
- [Struktura repozytorium](#struktura-repozytorium)
- [Instrukcja budowania i uruchamiania](#instrukcja-budowania-i-uruchamiania)
  - [Wymagania systemowe](#wymagania-systemowe)
  - [Kompilacja projektu](#kompilacja-projektu)
  - [Uruchamianie testów](#uruchamianie-testów)
  - [Uruchamianie aplikacji CLI (`tsp_cli`)](#uruchamianie-aplikacji-cli-tsp_cli)
  - [Automatyczny benchmark i analiza w Pythonie](#automatyczny-benchmark-i-analiza-w-pythonie)
- [Zbiory danych (Datasets)](#zbiory-danych-datasets)
- [Katalog `legacy/`](#katalog-legacy)

---

## Opis list laboratoryjnych

### Lista 0: Minimalne Drzewo Rozpinające (MST) i 2-aproksymacja
- **Cel:** Wyznaczenie wstępnego cyklu Hamiltona o gwarantowanym współczynniku aproksymacji $\le 2$ na podstawie nierówności trójkąta w metryce euklidesowej.
- **Zastosowane metody:**
  - Algorytm Prima wyznaczający Minimalne Drzewo Rozpinające (MST) w czasie $O(V^2)$ na grafie pełnym.
  - Przejście drzewa MST w głąb (pre-order DFS) z omijaniem powtórzonych wierzchołków (*shortcuts*).

### Lista 1: Przeszukiwanie Lokalne (Local Search 2-opt)
- **Cel:** Optymalizacja trasy metodą wspinaczkową w otoczeniu wyznaczonym przez operację odwracania podciągu $invert(\pi, i, j)$ (tzw. ruch **2-opt**).
- **Zastosowane metody:**
  - **$\Delta$-ewaluacja w czasie $O(1)$**: Zamiast przeliczać całą trasę w czasie $O(n)$, zmiana kosztu obliczana jest na podstawie 4 sąsiadujących krawędzi.
  - **Strategie przeszukiwania otoczenia:**
    - *Best Improvement* (pełny przegląd otoczenia $O(n^2)$ i wybór najlepszego ruchu),
    - *First Improvement* (zastosowanie pierwszego napotkanego ruchu poprawiającego),
    - *Random Sample* (losowa próbka $k$ ruchów).
  - Analiza wpływu rozwiązania początkowego: start losowy vs start z MST (Lista 0).

### Lista 2: Metaheurystyki Trajektorii (Simulated Annealing i Tabu Search)
- **Cel:** Pokonanie pułapek minimów lokalnych za pomocą zaawansowanych metaheurystyk trajektorii.
- **Simulated Annealing (Symulowane Wyżarzanie):**
  - Akceptacja gorszych rozwiązań zgodnie z rozkładem Boltzmanna / testem Metropolisa: $P = \exp(-\Delta / T)$.
  - Schemat geometrycznego schładzania: $T_{k+1} = \beta \cdot T_k$.
  - Parametry: $\alpha$ (temperatura początkowa: $T_0 = \alpha \cdot n$), $\beta$ (współczynnik schładzania), $\gamma$ (długość epoki), $\delta$ (warunek stopu na podstawie liczby kroków bez poprawy).
- **Tabu Search:**
  - Pamięć krótkotrwała zapobiegająca cyklom: macierz kadencji tabu dla par wierzchołków o dostępie $O(1)$.
  - **Kryterium aspiracji**: Zezwolenie na wykonanie ruchu znajdującego się na liście tabu, o ile prowadzi on do rozwiązania lepszego niż dotychczasowy rekord globalny.
  - Parametry: $\alpha$ (kadencja listy tabu), $\beta$ (maksymalna liczba iteracji bez poprawy rekordu).

### Lista 3: Metaheurystyki Populacyjne (Algorytm Genetyczny i Model Wyspowy)
- **Cel:** Równoległe przeszukiwanie przestrzeni rozwiązań przez ewoluującą populację osobników.
- **Operatory genetyczne:**
  - **Krzyżowanie (Crossover):**
    - **OX** (*Order Crossover*) – przenosi segment rodzica i uzupełnia brakujące wierzchołki z zachowaniem kolejności względnej drugiego rodzica.
    - **PMX** (*Partially Mapped Crossover*) – deterministyczne mapowanie pozycji między rodzicami.
    - **CX** (*Cycle Crossover*) – zachowuje bezwzględne pozycje miast z cykli rodzicielskich.
  - **Mutacja:**
    - `Insert` (przeniesienie wierzchołka w inną pozycję),
    - `Invert` (odwrócenie losowego podciągu),
    - `Swap` (zamiana dwóch wierzchołków).
  - **Selekcja:**
    - *Rank-based Roulette* (selekcja ruletkowa oparta na rangach posortowanej populacji),
    - *Tournament Selection* (turniej losowych $k$ osobników).
- **Model Wyspowy (Island Model):**
  - Podział populacji na $\beta \ge 1$ niezależnych podpopulacji (wysp).
  - Co $\delta$ pokoleń następuje migracja najlepszych osobników w topologii pierścienia (Ring Topology).
- **Model Memetyczny (GMA):**
  - Hybrydyzacja z lokalnym przeszukiwaniem (parametr $\pi > 0$) – doszlifowywanie potomków w każdym pokoleniu.

---

## Struktura repozytorium

```text
PWR_semestr_5_Algorytmy_Metaheurystyczne/
├── CMakeLists.txt              # Główna konfiguracja CMake (standard C++20, -O3)
├── README.md                   # Dokumentacja projektu
├── .gitignore                  # Pliki ignorowane przez Git
├── datasets/                   # Instancje testowe TSPLIB (.tsp)
│
├── include/tsp/                # Nagłówki biblioteki (C++20)
│   ├── core/                   # Types.hpp, TSPInstance.hpp, DistanceMatrix.hpp, Tour.hpp
│   ├── io/                     # TSPLoader.hpp, CSVExporter.hpp
│   ├── heuristics/             # MST.hpp (Prim + 2-approx DFS)
│   └── solvers/                # ITSPSolver.hpp, LocalSearch.hpp, SimulatedAnnealing.hpp,
│                               # TabuSearch.hpp, GeneticAlgorithm.hpp
│
├── src/                        # Implementacja biblioteki (.cpp)
│   ├── core/
│   ├── io/
│   ├── heuristics/
│   └── solvers/
│
├── apps/
│   └── tsp_cli.cpp             # Narzędzie CLI do uruchamiania algorytmów
├── tests/
│   └── test_main.cpp           # Testy jednostkowe wszystkich modułów i operatorów
├── scripts/
│   └── build.ps1               # Skrypt kompilacji (CMake lub bezpośredni g++)
│
├── analysis/                   # Środowisko analityczne
│   ├── scripts/
│   │   ├── benchmark.py        # Zautomatyzowany runner benchmarków
│   │   └── plotter.py          # Rysowanie tras 2D i krzywych zbieżności
│   ├── notebooks/
│   │   ├── TSP_Benchmark_Analysis.ipynb # Interaktywny notebook z analizą i wykresami
│   │   └── Raport_lista_*.ipynb         # Oryginalne notebooki uczelniane
│   └── results/                # Wygenerowane pliki CSV z wynikami
│
├── docs/                       # Dokumentacja i materiały uczelniane
│   ├── assignments/            # Treści zadań laboratoryjnych (labor*.pdf)
│   └── reports/                # Oryginalne raporty końcowe (Raport_lista_*.pdf)
│
└── legacy/                     # Oryginalny kod uczelniany z archiwum
    ├── lista_0/
    ├── lista_1/
    ├── lista_2/
    └── lista_3/
```

---

## Instrukcja budowania i uruchamiania

### Wymagania systemowe
* **Kompilator C++**: wspierający **C++20** (np. GCC $\ge 11$, Clang $\ge 13$ lub MSVC $\ge 2019$).
* **System budowania**: `CMake` $\ge 3.20$ lub skrypt `scripts/build.ps1` (automatycznie kompilujący przez `g++` w przypadku braku CMake w PATH).
* **Python** (opcjonalnie, do analizy i wykresów): Python $\ge 3.9$ z bibliotekami `pandas` oraz `matplotlib`.

---

### Kompilacja projektu

#### Opcja A: Za pomocą skryptu pomocniczego (Windows PowerShell)
```powershell
powershell -ExecutionPolicy Bypass -File scripts/build.ps1
```
Skrypt automatycznie skompiluje bibliotekę oraz programy `bin/tsp_cli.exe` i `bin/tsp_tests.exe`.

#### Opcja B: Za pomocą CMake
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

### Uruchamianie testów
Aby upewnić się, że parser, algorytm MST, ewaluacja delty oraz wszystkie solvery działają poprawnie:
```powershell
./bin/tsp_tests.exe
```

---

### Uruchamianie aplikacji CLI (`tsp_cli`)

Program `tsp_cli` przyjmuje ścieżkę do pliku `.tsp` oraz opcjonalne flagi konfiguracyjne:

```powershell
./bin/tsp_cli.exe <sciezka_do_pliku.tsp> [opcje]
```

#### Przykłady uruchomienia:

1. **Aproksymacja MST (Lista 0):**
   ```powershell
   ./bin/tsp_cli.exe datasets/131.tsp --solver mst
   ```

2. **Local Search 2-opt (Lista 1):**
   ```powershell
   # Best Improvement ze startem z MST i eksportem wyników do CSV:
   ./bin/tsp_cli.exe datasets/131.tsp --solver ls_best --init mst --export ls131

   # First Improvement ze startem losowym:
   ./bin/tsp_cli.exe datasets/131.tsp --solver ls_first --init random
   ```

3. **Simulated Annealing (Lista 2):**
   ```powershell
   ./bin/tsp_cli.exe datasets/131.tsp --solver sa --init mst --alpha 5.0 --beta 0.98 --export sa131
   ```

4. **Tabu Search (Lista 2):**
   ```powershell
   ./bin/tsp_cli.exe datasets/131.tsp --solver ts --init mst --alpha 0.5 --beta 5.0 --export ts131
   ```

5. **Algorytm Genetyczny / Wyspowy (Lista 3):**
   ```powershell
   # Model wyspowy: 3 wyspy, populacja 40 osobników na wyspę, krzyżowanie OX, migracja co 10 epok, memetyka pi=5:
   ./bin/tsp_cli.exe datasets/131.tsp --solver ga --crossover ox --islands 3 --pop 40 --migration 10 --memetic 5 --generations 50 --export ga131

   # Klasyczny memetyczny algorytm genetyczny z krzyżowaniem PMX:
   ./bin/tsp_cli.exe datasets/131.tsp --solver ga --crossover pmx --islands 1 --pop 50 --memetic 10 --generations 50
   ```

---

### Automatyczny benchmark i analiza w Pythonie

W folderze `analysis/` znajduje się zautomatyzowane środowisko do przeprowadzania eksperymentów i generowania raportów.

#### 1. Uruchomienie benchmarku masowego:
```powershell
python analysis/scripts/benchmark.py --datasets 10.tsp 131.tsp 237.tsp --solvers ls_best sa ts ga --repeats 3
```
Wyniki zostaną automatycznie zagregowane i zapisane do [analysis/results/benchmark_summary.csv](file:///d:/repositories/PWR_semestr_5_Algorytmy_Metaheurystyczne/analysis/results/benchmark_summary.csv).

#### 2. Interaktywny Jupyter Notebook:
Otwórz notebook [analysis/notebooks/TSP_Benchmark_Analysis.ipynb](file:///d:/repositories/PWR_semestr_5_Algorytmy_Metaheurystyczne/analysis/notebooks/TSP_Benchmark_Analysis.ipynb) w VS Code lub przeglądarce:
```powershell
jupyter notebook analysis/notebooks/TSP_Benchmark_Analysis.ipynb
```
Notebook pozwala na interaktywne uruchamianie eksperymentów, generowanie wykresów zbieżności oraz rysowanie wyznaczonych tras 2D.

---

## Zbiory danych (Datasets)
W katalogu `datasets/` znajdują się standardowe instancje problemu TSP w formacie TSPLIB (EUC_2D) o rozmiarach od $n = 10$ do $n = 2566$ wierzchołków:
* `10.tsp`, `131.tsp`, `237.tsp`, `343.tsp`, `379.tsp`, `380.tsp`, `395.tsp`, `411.tsp`, `423.tsp`, `436.tsp`, `662.tsp`, `1083.tsp`, `1483.tsp`, `1785.tsp`, `2086.tsp`, `2566.tsp`.

---

## Katalog `legacy/`
Katalog `legacy/` zawiera oryginalny kod źródłowy oddany w ramach laboratoriów na uczelni (`lista_0`, `lista_1`, `lista_2`, `lista_3`). Został zachowany w repozytorium w celach archiwalnych i porównawczych. Cała nowa, zoptymalizowana implementacja znajduje się w katalogach `include/`, `src/` oraz `apps/`.
