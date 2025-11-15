#include "header.h"
#include <random>
int main()
{



	ThreadPool pool(4);

	std::vector<int>randTen;
	std::vector<int>randHund;
	std::vector<int>randThou;
	std::vector<int>randMill;

	Task t1, t2, t3, t4;
	std::cout << "Started thread pool\n";
	t1.fn = [] {
		std::random_device rd;
		std::mt19937 gen(rd());
		//Ten max
		for (int i = 0; i < 5; i++)
		{
			std::uniform_int_distribution<> distr(0, 10);
			std::cout << "Generated: " << distr(gen) << "\n";
		}
		};

	t2.fn = [] {

		std::random_device rd;
		std::mt19937 gen(rd());
		//Hundred max
		for (int i = 0; i < 5; i++)
		{
			std::uniform_int_distribution<> distr(0, 100);
			std::cout << "Generated: " << distr(gen) << "\n";
		}
		};
	
	t3.fn = [] {
		std::random_device rd;
		std::mt19937 gen(rd());
		//Thousand max
		for (int i = 0; i < 5; i++)
		{
			std::uniform_int_distribution<> distr(0, 1000);
			std::cout << "Generated: " << distr(gen) << "\n";
		}
		};

	t4.fn = [] {
		std::random_device rd;
		std::mt19937 gen(rd());
		//Million max
		for (int i = 0; i < 5; i++)
		{
			std::uniform_int_distribution<> distr(0, 1000000);
			std::cout << "Generated: " << distr(gen) << "\n";
		}
		};

	std::cout << "Threads created\n";

	pool.submit(std::move(t1));
	pool.submit(std::move(t2));
	pool.submit(std::move(t3));
	pool.submit(std::move(t4));
	std::cout << "Threads moved\n";

	pool.shutdown();
	std::cout << "Shutting down\n";

	return 0;

}