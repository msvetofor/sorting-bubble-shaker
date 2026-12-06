#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <utility>
#include <algorithm>
#include <random>
using namespace std;

void generate_random_data(vector<int>& arr)
{
    mt19937 gen(73);
    uniform_int_distribution<int> dist(1, (int)arr.size());
    for (int i = 0; i < (int)arr.size(); i++) arr[i] = dist(gen);
}

void generate_sorted_data(vector<int>& arr)
{
    for (int i = 0; i < (int)arr.size(); i++) arr[i] = i + 1;
}

void generate_reversed_data(vector<int>& arr)
{
    for (int i = 0; i < (int)arr.size(); i++) arr[i] = (int)arr.size() - i;
}

void bubble_sort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) 
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) 
        {
            if (arr[j] > arr[j + 1]) 
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; 
    }
}

void cocktail_shaker_sort(vector<int>& arr)
{
    int n = arr.size();
    int left = 0;
    int right = n - 1;
    bool swapped = true;

    while (swapped) 
    {
        swapped = false;
        for (int i = left; i < right; i++) 
        {
            if (arr[i] > arr[i + 1]) 
            {
                swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        right--;
        if (!swapped) break;
        swapped = false;
        for (int i = right; i > left; i--) 
        {
            if (arr[i] < arr[i - 1]) 
            {
                swap(arr[i], arr[i - 1]);
                swapped = true;
            }
        }
        left++;
    }
}

double measure_sort_time(void (*sort_func)(vector<int>&), const vector<int>& data)
{
    vector<int> arr(data.begin(), data.end());
    auto start = chrono::high_resolution_clock::now();
    sort_func(arr);
    auto end = chrono::high_resolution_clock::now();
    return (double)chrono::duration_cast<chrono::microseconds>(end - start).count();
}

void add_to_file(const vector<double>& res, int n, ofstream& file)
{
    file << n << ";";
    for (size_t k = 0; k < res.size(); k++)
        file << (long long)res[k] << ";";
    file << "\n";
}

int main()
{
    setlocale(LC_ALL, "ru");
    const int TEST_RUNS = 10; 

    ofstream file_random("random_data.csv");
    file_random << "size;bubble_sort;cocktail_shaker_sort\n";
    ofstream file_sorted("sorted_data.csv");
    file_sorted << "size;bubble_sort;cocktail_shaker_sort\n";
    ofstream file_reversed("reversed_data.csv");
    file_reversed << "size;bubble_sort;cocktail_shaker_sort\n";

    for (int size = 500; size <= 10000; size += 500)
    {
        vector<int> data_random(size);
        generate_random_data(data_random);
        double avg_bubble_rand = 0, avg_cocktail_rand = 0;
        for (int t = 0; t < TEST_RUNS; t++) 
        {
            avg_bubble_rand += measure_sort_time(bubble_sort, data_random);
            avg_cocktail_rand += measure_sort_time(cocktail_shaker_sort, data_random);
        }
        add_to_file({ avg_bubble_rand / TEST_RUNS, avg_cocktail_rand / TEST_RUNS }, size, file_random);

        vector<int> data_sorted(size);
        generate_sorted_data(data_sorted);
        double avg_bubble_sorted = 0, avg_cocktail_sorted = 0;
        for (int t = 0; t < TEST_RUNS; t++) 
        {
            avg_bubble_sorted += measure_sort_time(bubble_sort, data_sorted);
            avg_cocktail_sorted += measure_sort_time(cocktail_shaker_sort, data_sorted);
        }
        add_to_file({ avg_bubble_sorted / TEST_RUNS, avg_cocktail_sorted / TEST_RUNS }, size, file_sorted);

        vector<int> data_reversed(size);
        generate_reversed_data(data_reversed);
        double avg_bubble_rev = 0, avg_cocktail_rev = 0;
        for (int t = 0; t < TEST_RUNS; t++) 
        {
            avg_bubble_rev += measure_sort_time(bubble_sort, data_reversed);
            avg_cocktail_rev += measure_sort_time(cocktail_shaker_sort, data_reversed);
        }
        add_to_file({ avg_bubble_rev / TEST_RUNS, avg_cocktail_rev / TEST_RUNS }, size, file_reversed);
    }

    file_random.close();
    file_sorted.close();
    file_reversed.close();

    cout << "Тестирование завершено." << endl;
}