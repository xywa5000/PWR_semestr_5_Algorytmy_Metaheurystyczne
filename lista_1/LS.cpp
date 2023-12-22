/*
Krzysztof Dobrucki
268507
Informatyka Algorytmiczna
Semestr 5
Algorytmy Metaheurystyczne
Laboratorium
Lista 1
*/
#include <bits/stdc++.h>

using namespace std;

bool isConvertibleToInt(const std::string &str)
{
    bool result = false;
    try
    {
        std::stoi(str);
        result = true;
    }
    catch (...)
    {
    }
    return result;
}

void read_input_data(int &data_size, string file_name, vector<pair<int, int>> &input)
{
    string line;
    ifstream input_file(file_name);

    if (!input_file.is_open())
    {
        std::cerr << "input error!" << std::endl;
    }

    while (getline(input_file, line))
    {
        string temp;
        stringstream ss(line);
        vector<string> v;
        while (getline(ss, temp, ' '))
        {
            v.push_back(temp);
        }
        if (isConvertibleToInt(v[0]))
        {
            pair<int, int> to_insert;
            to_insert.first = stoi(v[1]);
            to_insert.second = stoi(v[2]);
            input.push_back(to_insert);
        }
        else
        {
            if (v[0] == "DIMENSION")
            {
                data_size = stoi(v[2]);
            }
            else if (v[0] == "EOF")
            {
                break;
            }
        }
    }
}

void save_input_data(vector<pair<int, int>> &input, const std::string &filename)
{
    std::ofstream outFile(filename);

    if (!outFile.is_open())
    {
        std::cerr << "output error!" << std::endl;
    }
    outFile << "id;X;Y" << std::endl;
    for (int i = 0; i < input.size(); i++)
    {
        outFile << i + 1 << ";" << input[i].first << ";" << input[i].second << std::endl;
    }
    outFile.close();
}

void make_distances_board(int data_size, vector<vector<int>> &distances, vector<pair<int, int>> &input)
{
    for (int i = 0; i < data_size; ++i)
    {
        vector<int> row(data_size, 0);
        distances.push_back(row);
    }
    for (int i = 0; i < data_size; i++)
    {
        for (int j = 0; j < data_size; j++)
        {
            if (i == j)
            {
                distances[i][j] = 0;
            }
            else
            {
                distances[i][j] = (int)sqrt(pow((float)(input[i].first - input[j].first), 2) + pow((float)(input[i].second - input[j].second), 2)) + 0.5;
            }
        }
    }
}

// Funkcja do zapisu danych do pliku
void save_mst(const std::vector<int>& parent, const std::vector<std::vector<int>>& graph, const std::string& filename) {
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "Błąd podczas otwierania pliku do zapisu." << std::endl;
        return;
    }

    int V = parent.size();

    outFile << "v1;v2;w" << std::endl;

    for (int i = 1; i < V; ++i) {
        outFile << parent[i] + 1 << ";" << i + 1 << ";" << graph[i][parent[i]] << std::endl;
    }

    outFile.close();
}

// Funkcja do zwracania policzonej wartości
int calculate_mst_value(const std::vector<int>& parent, const std::vector<std::vector<int>>& graph) {
    int V = parent.size();
    int totalWeight = 0;

    for (int i = 1; i < V; ++i) {
        totalWeight += graph[i][parent[i]];
    }

    return totalWeight;
}

int findMinKeyVertex(const std::vector<int> &key, const std::vector<bool> &mstSet)
{
    int minKey = INT_MAX;
    int minIndex = -1;

    for (int v = 0; v < key.size(); ++v)
    {
        if (!mstSet[v] && key[v] < minKey)
        {
            minKey = key[v];
            minIndex = v;
        }
    }

    return minIndex;
}

// Algorytm Prima
vector<int> primMST(const std::vector<std::vector<int>> &graph)
{
    int V = graph.size();
    std::vector<int> parent(V, -1);
    std::vector<int> key(V, INT_MAX);
    std::vector<bool> mstSet(V, false);

    key[0] = 0;

    for (int count = 0; count < V - 1; ++count)
    {
        int u = findMinKeyVertex(key, mstSet);
        mstSet[u] = true;

        for (int v = 0; v < V; ++v)
        {
            if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    return parent;
}

int generateRandomNumber(int n)
{
    // Inicjalizacja generatora Mersenne Twister
    std::random_device rd;
    std::mt19937 gen(rd());

    // Definicja rozkładu równomiernego w zakresie (0, n-1)
    std::uniform_int_distribution<> dis(0, n - 1);

    // Generowanie losowej liczby
    int random_number = dis(gen);

    return random_number;
}

std::pair<int, int> generateTwoDifferentRandomNumbers(int n)
{
    // Inicjalizacja generatora Mersenne Twister
    std::random_device rd;
    std::mt19937 gen(rd());

    // Wylosowanie dwóch różnych liczb z zakresu (0, n-1)
    std::uniform_int_distribution<> dis(0, n - 1);

    int num1 = dis(gen);

    // Losuj num2 tak długo, aż będzie różne od num1
    int num2;
    do
    {
        num2 = dis(gen);
    } while (num2 == num1);

    if (num1 < num2)
        return {num1, num2};
    else
        return {num2, num1};
}

std::vector<int> generateRandomPermutation(int n)
{
    // Inicjalizacja generatora Mersenne Twister
    std::random_device rd;
    std::mt19937 gen(rd());

    // Tworzenie wektora od 0 do n-1
    std::vector<int> permutation(n);
    for (int i = 0; i < n; ++i)
    {
        permutation[i] = i;
    }

    // Mieszanie permutacji
    std::shuffle(permutation.begin(), permutation.end(), gen);

    return permutation;
}

void DFS(const std::vector<std::vector<int>> &graph, int v, std::vector<bool> &visited, std::vector<int> &traversalOrder)
{
    visited[v] = true;
    traversalOrder.push_back(v);

    for (int u = 0; u < graph.size(); ++u)
    {
        if (graph[v][u] && !visited[u])
        {
            DFS(graph, u, visited, traversalOrder);
        }
    }
}

void save_tsp(const std::vector<int>& travel_order, const std::vector<std::vector<int>>& distances, const std::string& filename) {
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "Błąd podczas otwierania pliku do zapisu." << std::endl;
        return;
    }

    outFile << "v1;v2;w" << std::endl;
    for (int i = 1; i < travel_order.size(); ++i) {
        int city1 = travel_order[i - 1] + 1;
        int city2 = travel_order[i] + 1;
        int weight = distances[travel_order[i - 1]][travel_order[i]];

        outFile << city1 << ";" << city2 << ";" << weight << std::endl;
    }

    // Connect last to first:
    int lastCity = travel_order.back() + 1;
    int firstCity = travel_order.front() + 1;
    int lastToFirstWeight = distances[travel_order.back()][travel_order.front()];
    outFile << lastCity << ";" << firstCity << ";" << lastToFirstWeight << std::endl;

    outFile.close();
}

vector<int> createGraphFromMST(const std::vector<int> &parent, const std::vector<std::vector<int>> &mstGraph, const int data_size, const int start_point)
{
    int V = parent.size();
    std::vector<std::vector<int>> resultGraph(V, std::vector<int>(V, 0));

    for (int i = 1; i < V; ++i)
    {
        resultGraph[parent[i]][i] = mstGraph[i][parent[i]];
        resultGraph[i][parent[i]] = mstGraph[i][parent[i]];
    }

    std::vector<int> traversalOrder;
    std::vector<bool> visited(resultGraph.size(), false);

    DFS(resultGraph, start_point, visited, traversalOrder);

    return traversalOrder;
}

/*KONIEC LISTY ZERO ^^^ - vvv POCZATEK LISTY PIERWSZEJ*/

int travel_order_value(const std::vector<int> travel_order, const std::vector<std::vector<int>> &distances, const int data_size)
{
    int travel_order_value = 0;
    for (int i = 1; i < data_size; i++)
    {
        travel_order_value += distances[travel_order[i - 1]][travel_order[i]];
    }
    return travel_order_value += distances[travel_order[0]][travel_order[data_size - 1]];
}

std::vector<int> invert(std::vector<int> state, int i, int j)
{
    while (i < j)
    {
        std::swap(state[i], state[j]);
        i++;
        j--;
    }
    return state;
}

std::tuple<vector<int>, int, int> local_search(const std::vector<int> travel_order, const std::vector<std::vector<int>> &distances, const int data_size, const int flag = -1)
{
    vector<int> current_state = travel_order;
    int current_value = travel_order_value(travel_order, distances, data_size);
    vector<int> candidate_state = travel_order;
    int candidate_value = current_value;
    int counter = 0;
    do
    {
        current_value = candidate_value;
        current_state = candidate_state;
        if (flag == -1)
        {
            for (int i = 0; i < data_size - 1; i++)
            {
                for (int j = i + 1; j < data_size; j++)
                {
                    vector<int> tmp_state = invert(current_state, i, j);
                    int tmp_value = travel_order_value(tmp_state, distances, data_size);
                    if (tmp_value < candidate_value)
                    {
                        candidate_state = tmp_state;
                        candidate_value = tmp_value;
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < flag; i++)
            {
                pair<int, int> tmp_invert_points = generateTwoDifferentRandomNumbers(data_size);
                vector<int> tmp_state = invert(current_state, tmp_invert_points.first, tmp_invert_points.second);
                int tmp_value = travel_order_value(tmp_state, distances, data_size);
                if (tmp_value < candidate_value)
                {
                    candidate_state = tmp_state;
                    candidate_value = tmp_value;
                }
            }
        }
        counter++;
    } while (current_value > candidate_value);

    return {current_state, current_value, counter};
}

int ls_mst(const std::vector<int> mst, const std::vector<std::vector<int>> &distances, const int data_size, const std::string &filename)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::tuple<vector<int>, int, int>> results;
    for (int i = 0; i < sqrt(data_size); i++)
    {
        /* a) */
        int start_point = generateRandomNumber(data_size);
        /* b) */
        vector<int> travel_order = createGraphFromMST(mst, distances, data_size, start_point);
        /* c) */
        results.push_back(local_search(travel_order, distances, data_size));
    }
    /* find avg */
    long long tsp_avg_value = 0;
    long long counter_avg_value = 0;
    for (int i = 0; i < results.size(); i++)
    {
        tsp_avg_value += std::get<1>(results[i]);
        counter_avg_value += std::get<2>(results[i]);
    }
    tsp_avg_value = tsp_avg_value / results.size();
    counter_avg_value = counter_avg_value / results.size();
    /* find best */
    vector<int> tsp_best_order;
    long long tsp_best_value = numeric_limits<int>::max();
    long long counter_best_value = numeric_limits<int>::max();
    for (int i = 0; i < results.size(); i++)
    {
        if (std::get<1>(results[i]) < tsp_best_value)
        {
            tsp_best_order = std::get<0>(results[i]);
            tsp_best_value = std::get<1>(results[i]);
            counter_best_value = std::get<2>(results[i]);
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);

    save_tsp(tsp_best_order, distances, filename);

    cout << "\n====================================\n\n";
    cout << "Zadanie 1: - " << duration.count() << " s\n";
    cout << "TSP average value: " << tsp_avg_value << "\n";
    cout << "Counter average value: " << counter_avg_value << "\n";
    cout << "\n";
    cout << "TSP best value: " << tsp_best_value << "\n";
    cout << "Counter best value: " << counter_best_value << "\n";
    cout << "Best found TSP:\n";
    for (int i = 0; i < tsp_best_order.size(); i++)
    {
        cout << tsp_best_order[i] << "; ";
    }
    cout << "\n\n====================================\n";

    return 0;
}

int ls_rnd_all(const std::vector<int> mst, const std::vector<std::vector<int>> &distances, const int data_size, const std::string &filename)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::tuple<vector<int>, int, int>> results;
    for (int i = 0; i < sqrt(data_size); i++)
    {
        /* a) */
        vector<int> travel_order = generateRandomPermutation(data_size);
        /* b) */
        results.push_back(local_search(travel_order, distances, data_size));
    }
    /* find avg */
    long long tsp_avg_value = 0;
    long long counter_avg_value = 0;
    for (int i = 0; i < results.size(); i++)
    {
        tsp_avg_value += std::get<1>(results[i]);
        counter_avg_value += std::get<2>(results[i]);
    }
    tsp_avg_value = tsp_avg_value / results.size();
    counter_avg_value = counter_avg_value / results.size();
    /* find best */
    vector<int> tsp_best_order;
    long long tsp_best_value = numeric_limits<int>::max();
    long long counter_best_value = numeric_limits<int>::max();
    for (int i = 0; i < results.size(); i++)
    {
        if (std::get<1>(results[i]) < tsp_best_value)
        {
            tsp_best_order = std::get<0>(results[i]);
            tsp_best_value = std::get<1>(results[i]);
            counter_best_value = std::get<2>(results[i]);
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);

    save_tsp(tsp_best_order, distances, filename);

    cout << "\n====================================\n\n";
    cout << "Zadanie 2: - " << duration.count() << " s\n";
    cout << "TSP average value: " << tsp_avg_value << "\n";
    cout << "Counter average value: " << counter_avg_value << "\n";
    cout << "\n";
    cout << "TSP best value: " << tsp_best_value << "\n";
    cout << "Counter best value: " << counter_best_value << "\n";
    cout << "Best found TSP:\n";
    for (int i = 0; i < tsp_best_order.size(); i++)
    {
        cout << tsp_best_order[i] << "; ";
    }
    cout << "\n\n====================================\n";

    return 0;
}

int ls_rnd_part(const std::vector<int> mst, const std::vector<std::vector<int>> &distances, const int data_size, const std::string &filename)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::tuple<vector<int>, int, int>> results;
    for (int i = 0; i < sqrt(data_size); i++)
    {
        /* a) */
        vector<int> travel_order = generateRandomPermutation(data_size);
        /* b) */
        results.push_back(local_search(travel_order, distances, data_size, data_size));
    }
    /* find avg */
    long long tsp_avg_value = 0;
    long long counter_avg_value = 0;
    for (int i = 0; i < results.size(); i++)
    {
        tsp_avg_value += std::get<1>(results[i]);
        counter_avg_value += std::get<2>(results[i]);
    }
    tsp_avg_value = tsp_avg_value / results.size();
    counter_avg_value = counter_avg_value / results.size();
    /* find best */
    vector<int> tsp_best_order;
    long long tsp_best_value = numeric_limits<int>::max();
    long long counter_best_value = numeric_limits<int>::max();
    for (int i = 0; i < results.size(); i++)
    {
        if (std::get<1>(results[i]) < tsp_best_value)
        {
            tsp_best_order = std::get<0>(results[i]);
            tsp_best_value = std::get<1>(results[i]);
            counter_best_value = std::get<2>(results[i]);
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);

    save_tsp(tsp_best_order, distances, filename);

    cout << "\n====================================\n\n";
    cout << "Zadanie 3 - " << duration.count() << " s\n";
    cout << "TSP average value: " << tsp_avg_value << "\n";
    cout << "Counter average value: " << counter_avg_value << "\n";
    cout << "\n";
    cout << "TSP best value: " << tsp_best_value << "\n";
    cout << "Counter best value: " << counter_best_value << "\n";
    cout << "Best found TSP:\n";
    for (int i = 0; i < tsp_best_order.size(); i++)
    {
        cout << tsp_best_order[i] << "; ";
    }
    cout << "\n\n====================================\n";

    return 0;
}

int main(int argc, char *argv[])
{
    /*importatnt variables*/
    int data_size;
    vector<pair<int, int>> graph;
    vector<vector<int>> distances;
    string file_name = argv[1];

    /*read data from file*/
    read_input_data(data_size, file_name, graph);
    save_input_data(graph, file_name + ".nodes.csv");

    /*fill distances matrix*/
    make_distances_board(data_size, distances, graph);

    /*computing MST*/
    vector<int> mst = primMST(distances);
    save_mst(mst, distances, file_name + ".mst.csv");
    cout << "Value of MST: " << calculate_mst_value(mst, distances) << "\n";

    /*Zadanie 1.*/
    if(ls_mst(mst, distances, data_size, file_name + ".1.csv") != 0){
        cout << "\033[1;31m" << "ERROR in Task 1!\n" << "\033[0m";
    }

    /*Zadanie 2.*/
    if(ls_rnd_all(mst, distances, data_size, file_name + ".2.csv") != 0){
        cout << "\033[1;31m" << "ERROR in Task 2!\n" << "\033[0m";
    }

    /*Zadanie 3.*/
    if(ls_rnd_part(mst, distances, data_size, file_name + ".3.csv") != 0){
        cout << "\033[1;31m" << "ERROR in Task 3!\n" << "\033[0m";
    }

    return 0;
}