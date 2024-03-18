# PWR_semestr_5_Algorytmy_Metaheurystyczne

Politechnika Wrocławska\
Wydział Informatyki i Telekomunikacji - W04\
Informatyka Algorytmiczna\
Semestr 5 - zimowy 2023/24\
Algorytmy Metaheurystyczne

***

scroll down to see the english version

***
# PL

## Ogólny opis

Repozytorium do kursu Algorytmy Metaheurystyczne realizowanego na Politechnice Wrocławskiej, wydział Informatyki i Telekomunikacji, kierunek Informatyka Algorytmiczna. Kurs realizowany podczas 5. semestru studiów w semestrze ziomowym 2023/2024. Kolejne listy to różne spojrzenia na próbę rozwiązania problemu komiwojażera.

## Struktura repozytorium

Szczegóły list zadań znajdują się w plikach *README.md* w konkretnych folderach.

### datasets

Dane testowe używane do testowania napisanego kodu w formacie **.tsp*. Każdy plik to opis jednego grafu euklidesowego, w którym $n = |V|$ zawarta jest w nazwie pliku. Przykładowa struktura pliku:
```
NAME: abc14                 # nazwa testu
COMMENT: Contributed by XYZ # komentarz
TYPE: TSP                   # typ problemu
DIMENSION: 14               # liczba wierzchołków - n
EDGE_WEIGHT_TYPE: EUC_2D    # typ wag krawędzi - w tym przypadku odległośc euklidesowa na płaszczyźnie
NODE_COORD_SECTION          # początek sekcji koordynatów - w kolejnych n liniach koordynaty kolejnych wierzchołków
1 a b                       # numer wierzchołka; współrzędna x; współrzędna y
2 c d
(...)
n y x
EOF                         # znak końca pliku
```

### lista_0

Lista zerowa - tworzenie cyklu Hamiltona w oparciu o przeszukiwanie w głąb minimalnego drzewa rozpinającego.

### lista_1

Lista pierwsza - **Algorytm Local Search** z zastosowaniem sąsiedztwa typu $invert(\pi, i, j)$. Badanie różnych warunków początkowych i parametrów przeszukań sąsiedztwa.

### lista_2

Lista druga - **Algorytm Symulowanego wyrzażania** oraz **Algorytm Tabu Search**. Badanie różnych kombinacji warunków początkowych i parametrów wejściowych.

### lista_3

Lista trzecia - **Algorytmy Populacyjne** oraz **Algorytmy Genetyczne**. Badanie różnych typów krzyżowania i mutacji oraz zastosowanie **Algorytmu Wyspowego**.

***
# EN

## General Description

Repository for the Metaheuristic Algorithms course at Wrocław University of Science and Technology, Faculty of Information and Communication Technology, majoring in Algorithmic Computer Science. The course is conducted during the 5th semester in the winter semester of 2023/2024. Successive lists represent different approaches to solving the traveling salesman problem.

## Repository Structure

Details of task lists can be found in the *README.md* files in specific folders.

### datasets

Test data used to test the implemented code in the **.tsp** format. Each file describes a euklidian graph with $n = |V|$ vertices included in the filename. An example file structure:

```
NAME: abc14                 # test name
COMMENT: Contributed by XYZ # comment
TYPE: TSP                   # problem type
DIMENSION: 14               # number of vertices - n
EDGE_WEIGHT_TYPE: EUC_2D    # edge weight type - in this case, Euclidean distance in 2D plane
NODE_COORD_SECTION          # beginning of the coordinates section - coordinates of each vertex in the next n lines
1 a b                       # vertex number; x-coordinate; y-coordinate
2 c d
(...)
n y x
EOF                         # end of file
```


### list_0

Zeroth list - creating a Hamiltonian cycle based on depth-first search of the minimum spanning tree.

### list_1

First list - **Local Search Algorithm** using the neighborhood type $invert(\pi, i, j)$. Exploration of different initial conditions and neighborhood search parameters.

### list_2

Second list - **Simulated Annealing Algorithm** and **Tabu Search Algorithm**. Exploration of different combinations of initial conditions and input parameters.

### list_3

Third list - **Population-based Algorithms** and **Genetic Algorithms**. Exploration of different types of crossover and mutation, as well as the application of the **Island Algorithm**.
