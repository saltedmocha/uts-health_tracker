#include "clilib.h"
#include "htlib.h"
#include <cstdint>
#include <cstdlib>
#include <ios>
#include <iostream>
#include <limits>


ht::WeeklyData *weekData = new ht::WeeklyData();


// Pembersih console / cmd tanpa bergantung
// Ke tipe atau jenis sistem operasi
void clrscrn()
{
	std::cout << "\033[2J\033[1;1H";
}


// Digunakan untuk menanyakan ulang
// Saat nilai yang dimasukan tidak sesuai
void resetInput(int start, int end)
{
	std::cout << "Tolong pilih angka: " << start << "-" << end << "\n";
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


// Ulangi permintaan input jika nilai lebih dari batas
// Atau input memiliki tipe data yang salah (Huruf atau kata)
int promptNumInput(int start, int end)
{
	int inputChoice;
	do {
		std::cout << "Pilihan : ";
		if (!(std::cin >> inputChoice)) {
			resetInput(start, end);
			continue;
		}

		if ((inputChoice >= start) && (inputChoice <= end)) {
			break;
		}

		std::cout << "Tolong pilih angka: " << start << "-" << end
			  << "\n";
	} while (true);


	return inputChoice;
}


void cli::inputMenu()
{
	ht::DayData selectedDay;


	std::cout << "Hari ke berapa? [1-7]: ";
	selectedDay.day = promptNumInput(1, 7);


	std::cout << "\n"
		  << "=== INPUT DATA HARI INI ===\n";

	// Dapatkan nilai maksimal dari angka
	// unsigned i8 akan menjadi 255
	std::cout << "1. Gelas air minum: ";
	selectedDay.dailyData.drinkCount =
		promptNumInput(0, std::numeric_limits<std::uint8_t>::max());

	std::cout << "2. Jumlah langkah: ";
	selectedDay.dailyData.stepCount =
		promptNumInput(0, std::numeric_limits<std::uint8_t>::max());

	std::cout << "3. Jam tidur hari ini: ";
	selectedDay.dailyData.sleepHourCount =
		promptNumInput(0, std::numeric_limits<std::uint8_t>::max());


	weekData->dailyData.push_back(selectedDay);
	std::cout << "\nData hari ke - " << static_cast<int>(selectedDay.day)
		  << " berhasil ditambahkan\n\n";

	cli::mainMenu();
}


bool selectOption(int option)
{
	clrscrn();


	switch (option) {
	case 1:
		cli::inputMenu();
		break;
	case 2:
		break;
	case 3:
		break;
	case 4:
		break;
	case 5:
		exit(EXIT_SUCCESS);
	default:
		return false;
	}

	return true;
}


void cli::mainMenu()
{
	std::cout << "=== MINI HEALTH TRACKER ===\n"
		  << "1. Input data hari ini\n"
		  << "2. Lihat statistik mingguan\n"
		  << "3. Cek rekomendasi kesehatan\n"
		  << "4. Reset data\n"
		  << "5. Keluar\n";


	int inputChoice = promptNumInput(1, 5);
	selectOption(inputChoice);
}
