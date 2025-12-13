#include "clilib.h"
#include <iostream>
#include <string>

void inputMenu(int option)
{
	switch (option) {
	case 1:
		std::cout << "Test case\n";
		break;
	}
}

void mainMenu()
{
	std::string optionsText =
		"===MINI HEALTH TRACKER===\n1. Input data hari ini\n2. Lihat statistik mingguan\n3. Cek rekomendasi kesehatan\n4. Reset data\n5. Keluar\n";
	std::cout << optionsText << "Pilihan: ";
	int inputChoice;
	std::cin >> inputChoice;

	inputMenu(inputChoice);
}
