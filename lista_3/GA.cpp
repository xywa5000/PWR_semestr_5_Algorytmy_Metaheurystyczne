/*
Krzysztof Dobrucki
268507
Informatyka Algorytmiczna
Semestr 5
Algorytmy Metaheurystyczne
Laboratorium
Lista 3
Genetic Algorithm + memetic and islands models
*/

#include <bits/stdc++.h>
#include <iostream>
#include <thread>
#include <vector>
#include <functional>

using namespace std;

//============================= UTILS_BEGIN ======================================================//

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

void save_tsp(const std::vector<int> &travel_order, const std::vector<std::vector<int>> &distances, const std::string &filename)
{
    std::ofstream outFile(filename);

    if (!outFile.is_open())
    {
        std::cerr << "Błąd podczas otwierania pliku do zapisu." << std::endl;
        return;
    }

    outFile << "v1;v2;w" << std::endl;
    for (int i = 1; i < travel_order.size(); ++i)
    {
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

//============================= UTILS_END ========================================================//

//============================= GENERATORS_BEGIN =================================================//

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

double generateRandomProbability()
{
    // Inicjalizacja generatora Mersenne Twister
    std::random_device rd;
    std::mt19937 gen(rd());

    // Definicja rozkładu równomiernego w zakresie (0.0, 1.0)
    std::uniform_real_distribution<double> dis(0.0, 1.0);

    // Generowanie losowej liczby
    double random_number = dis(gen);

    return random_number;
}

//============================= GENERATORS_END ===================================================//

//============================= TSP_TOOLS_BEGIN ==================================================//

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

std::vector<int> insert(std::vector<int> state)
{
    int point = generateRandomNumber(state.size() - 1) + 1;
    if (point >= 0 && point < state.size())
    {
        int temp = state[0];
        for (int i = 0; i < point; ++i)
        {
            state[i] = state[i + 1];
        }
        state[point] = temp;
    }
    return state;
}

pair<int, std::vector<int>> local_search(const std::vector<int> travel_order, const std::vector<std::vector<int>> &distances, const int data_size, const int pi)
{
    pair<int, std::vector<int>> best_solution(std::make_pair(0, std::vector<int>(data_size)));
    best_solution.first = travel_order_value(travel_order, distances, data_size);
    best_solution.second = travel_order;
    vector<int> candidate_state = best_solution.second;
    int candidate_value = best_solution.first;

    for (int i = 0; i < pi; i++)
    {
        best_solution.first = candidate_value;
        best_solution.second = candidate_state;

        for (int i = 0; i < data_size - 1; i++)
        {
            for (int j = i + 1; j < data_size; j++)
            {
                vector<int> tmp_state = invert(best_solution.second, i, j);
                int tmp_value = travel_order_value(tmp_state, distances, data_size);
                if (tmp_value < candidate_value)
                {
                    candidate_state = tmp_state;
                    candidate_value = tmp_value;
                }
            }
        }
    }

    return best_solution;
}

//============================= TSP_TOOLS_END ====================================================//

//============================= CROSSOVER_BEGIN ==================================================//

pair<std::vector<int>, std::vector<int>> PMX(std::vector<int> first, std::vector<int> second)
{
    int size = first.size();
    std::vector<int> child1(size, -1);
    std::vector<int> child2(size, -1);

    // Choose two random points for crossover
    int point1 = rand() % size;
    int point2 = rand() % size;

    if (point1 > point2)
        std::swap(point1, point2);

    // Copy selected range from first parent to children
    for (int i = point1; i <= point2; ++i)
    {
        child1[i] = first[i];
        child2[i] = second[i];
    }

    // Map elements from the selected range in parent 1 to their positions in parent 2
    std::unordered_map<int, int> mapping;
    for (int i = point1; i <= point2; ++i)
        mapping[second[i]] = first[i];

    // Fill in the rest of the children using PMX method
    for (int i = 0; i < size; ++i)
    {
        if (i < point1 || i > point2)
        {
            int temp = second[i];
            while (mapping.find(temp) != mapping.end())
                temp = mapping[temp];
            child1[i] = temp;
        }

        if (i < point1 || i > point2)
        {
            int temp = first[i];
            while (mapping.find(temp) != mapping.end())
                temp = mapping[temp];
            child2[i] = temp;
        }
    }

    return std::make_pair(child1, child2);
}

pair<std::vector<int>, std::vector<int>> OX(std::vector<int> first, std::vector<int> second)
{
    int size = first.size();
    std::vector<int> child1(size, -1);
    std::vector<int> child2(size, -1);

    // Choose two random points for crossover
    int point1 = rand() % size;
    int point2 = rand() % size;

    if (point1 > point2)
        std::swap(point1, point2);

    // Copy selected range from first parent to children
    for (int i = point1; i <= point2; ++i)
    {
        child1[i] = first[i];
        child2[i] = second[i];
    }

    // Fill in the rest of the children using OX method
    for (int i = 0; i < size; ++i)
    {
        if (i < point1 || i > point2)
        {
            int index = (point2 + 1) % size;
            int temp = second[index];
            while (std::find(child1.begin(), child1.end(), temp) != child1.end())
            {
                index = (index + 1) % size;
                temp = second[index];
            }
            child1[i] = temp;
        }

        if (i < point1 || i > point2)
        {
            int index = (point2 + 1) % size;
            int temp = first[index];
            while (std::find(child2.begin(), child2.end(), temp) != child2.end())
            {
                index = (index + 1) % size;
                temp = first[index];
            }
            child2[i] = temp;
        }
    }

    return std::make_pair(child1, child2);
}

pair<std::vector<int>, std::vector<int>> CX(std::vector<int> first, std::vector<int> second)
{
    int size = first.size();
    std::vector<int> child1(size, -1);
    std::vector<int> child2(size, -1);

    // Choose a random starting point
    int start = rand() % size;
    int current = start;
    std::vector<bool> visited(size, false);

    // Perform cycle crossover
    do
    {
        child1[current] = first[current];
        child2[current] = second[current];
        visited[current] = true;

        // Find the corresponding city in the other parent
        current = std::find(second.begin(), second.end(), first[current]) - second.begin();
    } while (current != start && !visited[current]);

    // Fill in the missing cities in children
    for (int i = 0; i < size; ++i)
    {
        if (!visited[i])
        {
            child1[i] = second[i];
            child2[i] = first[i];
        }
    }

    return std::make_pair(child1, child2);
}

//============================= CROSSOVER_END ====================================================//

//============================= GENETIC_ALGORITHM_BEGIN ==========================================//

vector<double> create_probability_vector(const int data_size)
{
    std::vector<double> probabilities(data_size);
    double total_probability = 0.0;

    for (int i = 0; i < data_size; ++i)
    {
        probabilities[i] = i * 0.1;
        total_probability += probabilities[i];
    }

    for (int i = 0; i < data_size; ++i)
    {
        probabilities[i] /= total_probability;
    }
    for (int i = 1; i < data_size; ++i)
    {
        probabilities[i] += probabilities[i - 1];
    }

    return probabilities;
}

vector<vector<pair<int, std::vector<int>>>> create_start_population(const std::vector<std::vector<int>> &distances, const int data_size, const int beta, const int gamma)
{
    vector<vector<pair<int, std::vector<int>>>> population(beta, std::vector<std::pair<int, std::vector<int>>>(gamma, std::make_pair(0, std::vector<int>(data_size))));
    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma; j++)
        {
            population[i][j].second = generateRandomPermutation(data_size);
            population[i][j].first = travel_order_value(population[i][j].second, distances, data_size);
        }
        std::sort(population[i].begin(), population[i].end());
    }

    return population;
}

vector<vector<pair<int, int>>> selection(const vector<double> &probability_vector, const int beta, const int gamma)
{
    vector<vector<pair<int, int>>> selected_pairs(beta, std::vector<std::pair<int, int>>(gamma / 2, std::make_pair(0, 0)));
    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma / 2; j++)
        {
            double p1 = generateRandomProbability();
            double p2 = generateRandomProbability();
            for (int k = gamma - 2; k >= 0; k--)
            {
                if (probability_vector[k] < p1)
                    selected_pairs[i][j].first = k + 1;
                if (probability_vector[k] < p2)
                    selected_pairs[i][j].second = k + 1;
            }
        }
    }

    return selected_pairs;
}

vector<vector<pair<int, std::vector<int>>>> crossover(const vector<vector<pair<int, std::vector<int>>>> &population, const vector<vector<pair<int, int>>> selected_pairs, const int data_size, const string &alfa, const int beta, const int gamma)
{
    vector<vector<pair<int, std::vector<int>>>> new_generation(beta, std::vector<std::pair<int, std::vector<int>>>(gamma, std::make_pair(0, std::vector<int>(data_size))));
    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma / 2; j++)
        {
            pair<std::vector<int>, std::vector<int>> child;
            if (alfa == "PMX")
            {
                child = PMX(population[i][selected_pairs[i][j].first].second, population[i][selected_pairs[i][j].second].second);
            }
            else if (alfa == "OX")
            {
                child = OX(population[i][selected_pairs[i][j].first].second, population[i][selected_pairs[i][j].second].second);
            }
            else
            {
                child = CX(population[i][selected_pairs[i][j].first].second, population[i][selected_pairs[i][j].second].second);
            }
            new_generation[i][2 * j].second = child.first;
            new_generation[i][2 * j + 1].second = child.second;
        }
    }

    return new_generation;
}

vector<pair<int, int>> special_selection(const vector<double> &probability_vector, const int beta, const int gamma)
{
    vector<pair<int, int>> selected_pairs(beta);
    double p1 = generateRandomProbability();
    double p2 = generateRandomProbability();
    int first = 0;
    int second = 0;
    for (int k = gamma - 2; k >= 0; k--)
    {
        if (probability_vector[k] < p1)
            selected_pairs[0].first = k + 1;
        if (probability_vector[k] < p2)
            selected_pairs[beta - 1].second = k + 1;
    }
    for (int i = 1; i < beta; i++)
    {
        double p1 = generateRandomProbability();
        double p2 = generateRandomProbability();
        for (int k = gamma - 2; k >= 0; k--)
        {
            if (probability_vector[k] < p1)
                selected_pairs[i].first = k + 1;
            if (probability_vector[k] < p2)
                selected_pairs[i - 1].second = k + 1;
        }
    }

    return selected_pairs;
}

void special_crossover(vector<vector<pair<int, std::vector<int>>>> &population, const vector<pair<int, int>> selected_pairs, const string &alfa, const int beta, const int gamma)
{
    for (int i = 0; i < beta; i++)
    {
        pair<std::vector<int>, std::vector<int>> child;
        if (alfa == "PMX")
        {
            child = PMX(population[i][selected_pairs[i].first].second, population[i][selected_pairs[i].second].second);
        }
        else if (alfa == "OX")
        {
            child = OX(population[i][selected_pairs[i].first].second, population[i][selected_pairs[i].second].second);
        }
        else
        {
            child = CX(population[i][selected_pairs[i].first].second, population[i][selected_pairs[i].second].second);
        }
        if (i != beta - 1)
        {
            population[i][0].second = child.first;
            population[i + 1][1].second = child.second;
        }
        else
        {
            population[i][0].second = child.first;
            population[0][1].second = child.second;
        }
    }
}

vector<vector<pair<int, std::vector<int>>>> mutation(const vector<vector<pair<int, std::vector<int>>>> &population, const int data_size, const int beta, const int gamma, const double sigma)
{
    vector<vector<pair<int, std::vector<int>>>> mutations(beta, std::vector<std::pair<int, std::vector<int>>>(gamma, std::make_pair(0, std::vector<int>(data_size))));
    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma; j++)
        {
            if (generateRandomProbability() < sigma)
            {
                mutations[i][j].second = insert(population[i][j].second);
            }
            else
            {
                mutations[i][j].second = population[i][j].second;
            }
        }
    }

    return mutations;
}

void evaluation(const std::vector<std::vector<int>> &distances, const int data_size, vector<vector<pair<int, std::vector<int>>>> &population, const int beta, const int gamma)
{

    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma; j++)
        {
            population[i][j].first = travel_order_value(population[i][j].second, distances, data_size);
        }
    }
}

void memetics(const std::vector<std::vector<int>> &distances, const int data_size, vector<vector<pair<int, std::vector<int>>>> &population, const int beta, const int gamma, const int pi)
{

    for (int i = 0; i < beta; i++)
    {
        for (int j = 0; j < gamma; j++)
        {
            pair<int, std::vector<int>> tmp = local_search(population[i][j].second, distances, data_size, pi);
            population[i][j].second = tmp.second;
            population[i][j].first = tmp.first;
        }
    }
}

pair<int, std::vector<int>> find_best(pair<int, std::vector<int>> best_solution, vector<vector<pair<int, std::vector<int>>>> &population, const int beta, const int gamma)
{
    for (int i = 0; i < beta; i++)
    {
        std::sort(population[i].begin(), population[i].end());
    }
    for (int i = 0; i < beta; i++)
    {
        if (population[i][gamma - 1].first < best_solution.first)
        {
            best_solution.first = population[i][gamma - 1].first;
            best_solution.second = population[i][gamma - 1].second;
        }
    }
    return best_solution;
}

int genetic_algorithm(const std::vector<std::vector<int>> &distances, const int data_size, const std::string &filename, const std::string &alfa, const int beta, const int gamma, const int delta, const int pi, const int sigma, const int omega, const bool mt)
{
    vector<vector<pair<int, std::vector<int>>>> population = create_start_population(distances, data_size, beta, gamma);
    vector<double> probability_vector = create_probability_vector(data_size);
    pair<int, std::vector<int>> best_solution(numeric_limits<int>::max(), generateRandomPermutation(data_size));
    for (int i = 0; i < omega; i++)
    {
        if ((i + 1) % delta != 0)
        {
            vector<vector<pair<int, int>>> selected_pairs = selection(probability_vector, beta, gamma);
            population = crossover(population, selected_pairs, data_size, alfa, beta, gamma);
        }
        else
        {
            // TODO
            vector<pair<int, int>> selected_pairs = special_selection(probability_vector, beta, gamma);
            special_crossover(population, selected_pairs, alfa, beta, gamma);
        }
        population = mutation(population, data_size, beta, gamma, sigma);
        evaluation(distances, data_size, population, beta, gamma);
        memetics(distances, data_size, population, beta, gamma, pi);
        best_solution = find_best(best_solution, population, beta, gamma);

        if ((((i + 1) * 100) / omega) % 10 == 0)
            std::cout << alfa << " progress: " << ((i + 1) * 100) / omega << "%"
                      << "\n";
    }

    save_tsp(best_solution.second, distances, filename + "." + alfa + ".csv");

    cout << alfa << " Best solution value: \n"
         << best_solution.first << "\n";
    if (!mt)
    {
        cout << "Best solution order: \n";
        for (int i = 0; i < data_size; i++)
            cout << best_solution.second[i] << " ";
    }

    return 0;
}

//============================= GENETIC_ALGORITHM_END ============================================//

int main(int argc, char *argv[])
{
    /*importatnt variables*/
    int data_size;
    vector<pair<int, int>> graph;
    vector<vector<int>> distances;

    /*arguments*/
    string file_name = argv[1];       // nazwa pliku wejściowego
    string alfa = argv[2];            // typ krzyżowania                   - PMX; OX; CX; ALL
    int beta = std::stoi(argv[3]);    // liczba wysp                       - beta > 0
    int gamma = std::stoi(argv[4]);   // liczba osobników na wyspę         - gamma > 0 AND 2 | gamma
    int delta = std::stoi(argv[5]);   // crossover wysp (co ile iteracji)  - delta > 0
    int pi = std::stoi(argv[6]);      // liczba cykli memetycznych         - pi > 0
    float sigma = std::stof(argv[7]); // prawdopodobieństwo mutacji        - 0 <= sigma <= 1
    int omega = std::stoi(argv[8]);   // warunek stopu                     - omega > 0

    /*read data from file*/
    read_input_data(data_size, file_name, graph);
    save_input_data(graph, file_name + ".nodes.csv");

    /*fill distances matrix*/
    make_distances_board(data_size, distances, graph);

    /*Start genetic algorithm*/
    if (alfa != "ALL")
    {
        genetic_algorithm(distances, data_size, file_name, alfa, beta, gamma, delta, pi, sigma, omega, false);
    }
    else
    {
        std::thread thread1([&]()
                            { return genetic_algorithm(distances, data_size, file_name, "PMX", beta, gamma, delta, pi, sigma, omega, true); });
        std::thread thread2([&]()
                            { return genetic_algorithm(distances, data_size, file_name, "CX", beta, gamma, delta, pi, sigma, omega, true); });
        std::thread thread3([&]()
                            { return genetic_algorithm(distances, data_size, file_name, "OX", beta, gamma, delta, pi, sigma, omega, true); });

        thread1.join();
        thread2.join();
        thread3.join();
    }

    return 0;
}