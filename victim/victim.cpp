#include <iostream>
#include <Windows.h>

int main()
{

	long long data = 11111111111;
	long long data2 = 22222222222;
	
	short data3 = 6282;
	std::cout << &data << "\n";
	std::cout << &data2 << "\n";
	std::cout << &data3 << "\n";

	std::cin.get();

	while (true)
	{
		Sleep(1000);
		std::cout << data << "\n";
		std::cout << data2 << "\n";
		std::cout << data3 << "\n";
	}


	return 0;
}