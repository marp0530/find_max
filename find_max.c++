#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <random>
#include <chrono>

std::vector<std::vector<int>> logic(const std::vector<int>& v);
void print_result(const std::vector<std::vector<int>>& v);

#define N_MIN 2
#define N_MAX 10000

int main(int ac, char* av[])
{
	if (ac != 2)
	{
		std::cout << "usage: <iteration count>" << std::endl;
		return (0);
	}

	int iteration;

	//arg check
	char* iteration_str = av[1];
	try
	{
		std::string arg = iteration_str;
		size_t pos;

		int num = std::stoi(arg, &pos);
		if (pos != arg.length())
		{
			throw std::invalid_argument("Extra characters after number");
		}

		iteration = num;
	}
	catch (const std::invalid_argument& e)
	{
		std::cerr << "Error: '" << iteration_str << "' is not a valid number." << std::endl;
		return (1);
	}
	catch (const std::out_of_range& e)
	{
		std::cerr << "Error: '" << iteration_str << "' is out of range for int." << std::endl;
		return (1);
	}

	// iteration

	
	for (int i = 0; i < iteration; i++)
	{
		// make random numbers
		std::random_device rd;
		std::mt19937 gen(rd());

		std::uniform_int_distribution<int> n_dist(N_MIN, N_MAX);

		int n = n_dist(gen);

		std::uniform_int_distribution<int> value_dist(1, n);
		std::vector<int> numbers(n);
		for (int i = 0; i < n; i++)
		{
			numbers[i] = value_dist(gen);
			std::cout << "numbers[" << i << "]:" << numbers[i] << std::endl;
		}
		//

		auto start = std::chrono::high_resolution_clock::now();

		logic(numbers);

		auto end = std::chrono::high_resolution_clock::now();

		auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

		std::cout << "TEST:" << i + 1 << std::endl; 
    	std::cout << "Elements (n): " << n << std::endl;
    	std::cout << "Execution time: " << duration.count() << " microseconds" << std::endl;
    	std::cout << "Execution time: " << duration.count() / 1000.0 << " milliseconds" << std::endl;
	}

	//

    return (0);
}

void print_result(const std::vector<std::vector<int>>& v)
{
	size_t n = v.size();

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			std::cout << "B[" << i + 1 << "," << j + 1 << "] = " << v[i][j] << std::endl; 
		}
	}
}

std::vector<std::vector<int>> logic(const std::vector<int>& v)
{
	int n = v.size();
	std::vector<std::vector<int>> result(n, std::vector<int>(n));

	for (int i = 0; i < n; i++)
	{
		int max = 0;
		for (int j = 0; j < n; j++)
		{
			if (i <= j)
			{
				if (v[j] > max)
					max = v[j];
				result[i][j] = max;
			}
		}
	}

	return (result);
}