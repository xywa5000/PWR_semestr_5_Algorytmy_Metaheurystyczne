/*
Krzysztof Dobrucki
268507
Informatyka Algorytmiczna
Semestr 5
Jezyki Formalne i Techniki Translacji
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

int save_mst(const std::vector<int> &parent, const std::vector<std::vector<int>> &graph, const std::string &filename)
{
    std::ofstream outFile(filename);

    if (!outFile.is_open())
    {
        std::cerr << "output error!" << std::endl;
        return -1;
    }

    int V = parent.size();
    int totalWeight = 0;

    outFile << "v1;v2;w" << std::endl;

    for (int i = 1; i < V; ++i)
    {
        totalWeight += graph[i][parent[i]];
        outFile << parent[i] + 1 << ";" << i + 1 << ";" << graph[i][parent[i]] << std::endl;
    }

    outFile.close();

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

int save_mst_tsp(std::vector<int> travel_order, std::vector<std::vector<int>> &distances, const std::string &filename)
{
    std::ofstream outFile(filename);

    if (!outFile.is_open())
    {
        std::cerr << "output error!" << std::endl;
        return -1;
    }

    outFile << "v1;v2;w" << std::endl;
    int sum = 0;
    for (int i = 1; i < travel_order.size(); i++)
    {
        sum += distances[travel_order[i - 1]][travel_order[i]];
        outFile << travel_order[i - 1] + 1 << ";" << travel_order[i] + 1 << ";" << distances[travel_order[i - 1]][travel_order[i]] << std::endl;
    }
    sum += distances[travel_order[travel_order.size() - 1]][travel_order[0]];
    outFile << travel_order[travel_order.size() - 1] + 1 << ";" << travel_order[0] + 1 << ";" << distances[travel_order[travel_order.size() - 1]][travel_order[0]] << std::endl;
    outFile.close();

    return sum;
}

vector<int> createGraphFromMST(const std::vector<int> &parent, const std::vector<std::vector<int>> &mstGraph)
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

    DFS(resultGraph, 0, visited, traversalOrder);

    return traversalOrder;
}

std::vector<int> generateRandomPermutation(std::vector<int> permutation)
{

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(permutation.begin(), permutation.end(), rng);

    return permutation;
}

vector<vector<int>> generate_permutations(int upper_limit, int permutation_number)
{
    vector<vector<int>> permutations;
    std::vector<int> permutation;
    for (int i = 0; i < upper_limit; i++)
    {
        permutation.push_back(i);
    }
    for (int i = 0; i < permutation_number; i++)
    {
        std::vector<int> random_permutation = generateRandomPermutation(permutation);
        permutations.push_back(random_permutation);
    }
    return permutations;
}

vector<int> compute_random_tps(vector<vector<int>> permutations, const std::vector<std::vector<int>> &distances)
{
    vector<int> results;
    for (int j = 0; j < permutations.size(); j++)
    {
        int prev = permutations[j][0];
        int sum = 0;
        for (int i = 1; i < permutations[j].size() - 1; i++)
        {
            sum += distances[prev][permutations[j][i]];
            prev = permutations[j][i];
        }
        sum += distances[prev][permutations[j][0]];
        results.push_back(sum);
    }
    return results;
}

vector<int> save_results(vector<int> results, int mst_value, int tsp_value, const std::string &filename)
{
    vector<int> processed_results;
    vector<int> temp_a;
    vector<int> temp_b;
    int sum_a = 0;
    int sum_b = 0;

    std::ofstream outFile(filename);

    if (!outFile.is_open())
    {
        std::cerr << "output error!" << std::endl;
    }

    outFile << "groups; result_value" << std::endl;
    outFile << "MST; " << mst_value << std::endl;
    outFile << "TSP; " << tsp_value << std::endl;
    for (int i = 0; i < results.size(); i += 10)
    {
        int local_min = results[i];
        for (int j = i + 1; j < i + 10; j++)
        {
            if (local_min > results[j])
            {
                local_min = results[j];
            }
        }
        temp_a.push_back(local_min);
    }
    for (int i = 0; i < temp_a.size(); i++)
    {
        sum_a += temp_a[i];
    }
    outFile << "100_of_10; " << sum_a / temp_a.size() << std::endl;
    processed_results.push_back(sum_a / temp_a.size());

    for (int i = 0; i < results.size(); i += 50)
    {
        int local_min = results[i];
        for (int j = i + 1; j < i + 50; j++)
        {
            if (local_min > results[j])
            {
                local_min = results[j];
            }
        }
        temp_b.push_back(local_min);
    }
    for (int i = 0; i < temp_b.size(); i++)
    {
        sum_b += temp_b[i];
    }
    outFile << "20_of_50; " << sum_b / temp_b.size() << std::endl;
    processed_results.push_back(sum_b / temp_b.size());

    int min_c = results[0];
    for (int i = 1; i < results.size(); i++)
    {
        if (min_c > results[i])
        {
            min_c = results[i];
        }
    }
    outFile << "1_of_1000; " << min_c << std::endl;
    processed_results.push_back(min_c);

    return processed_results;
}

int main(int argc, char *argv[])
{
    /*importatnt variables*/
    int data_size;
    int permutation_number = 1000;
    vector<pair<int, int>> input;
    vector<vector<int>> distances;
    vector<vector<int>> permutations;
    vector<int> results;
    vector<int> processed_results;
    string file_name = argv[1];

    /*read data from file*/
    read_input_data(data_size, file_name, input);
    save_input_data(input, file_name + ".nodes.csv");

    /*fill distances matrix*/
    make_distances_board(data_size, distances, input);

    /*computing MST*/
    vector<int> mst = primMST(distances);
    int mst_value = save_mst(mst, distances, file_name + ".mst.csv");
    cout << "Value of MST: " << mst_value << "\n";

    /*TSP based on MST*/
    vector<int> travel_order = createGraphFromMST(mst, distances);
    int tsp_based_on_mst_value = save_mst_tsp(travel_order, distances, file_name + ".tsp.csv");
    cout << "Value of TSP based on MST: " << tsp_based_on_mst_value << "\n";

    /*genreate 1000 permutation*/
    permutations = generate_permutations(data_size, permutation_number);
    results = compute_random_tps(permutations, distances);
    processed_results = save_results(results, mst_value, tsp_based_on_mst_value, file_name + ".rand.csv");
    cout << "Average of the minimums for every 10 consecutive draws: " << processed_results[0] << "\n";
    cout << "Average of the minimums for every 50 consecutive draws: " << processed_results[1] << "\n";
    cout << "Average of all draws: " << processed_results[2] << "\n";

    return 0;
}