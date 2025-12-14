#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <limits>


struct DayData {
	int drinkCount[7], sleepCount[7], stepCount[7];
};


// Digunakan untuk menanyakan ulang
// Saat nilai yang dimasukan tidak sesuai
// Dengan nlai yang dibutuhkan
void resetInput(int start, int end)
{
	std::cout << "Tolong pilih angka: " << start << "-" << end << "\n";
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Ulangi permintaan input jika nilai lebih dari batas
// Atau input memiliki tipe data yang salah (Huruf atau kata)
int promptNumInput(std::string placeholder, int start, int end)
{
	int inputChoice;
	do {
		std::cout << placeholder;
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

// Pembersih console / cmd tanpa bergantung
// Ke tipe atau jenis sistem operasi
void clrscrn()
{
	std::cout << "\033[2J\033[1;1H";
}

void exitFunction()
{
	std::cout << "Terima kasih, program akan ditutup...\n";
	exit(EXIT_SUCCESS);
}

bool returnSelection()
{
	std::cout << "1. Kembali ke menu utama\n" << "2. Keluar\n";
	int returnInput = promptNumInput("Pilihan: ", 1, 2);

	bool optionGuard = true;
	do {
		switch (returnInput) {
		case 1:
			clrscrn();
			return true;
		case 2:
			exitFunction();
		default:
			continue;
		}
	} while (optionGuard);

	return true;
}

void inputData(int drinkCount[7], int sleepCount[7], int stepCount[7])
{
	clrscrn();

	int hari = promptNumInput("\nHari ke-berapa? (1-7): ", 1, 7);
	std::cout << "=== Input data hari ini ===\n";
	drinkCount[hari - 1] = promptNumInput("1. Gelas air minum : ", 0, 200);
	stepCount[hari - 1] = promptNumInput("2. Jumlah langkah : ", 0, 50000);
	sleepCount[hari - 1] = promptNumInput("3. Jam tidur semalam: ", 0, 24);

	std::cout << "Data tersimpan!\n";
}

void weeklyStat(DayData dayData)
{
	clrscrn();

	std::cout
		<< "\n========================== Statistik minggu ini ==========================\n"
		<< "\tHari\t|\tAir\t|\tLangkah \t|\tTidur\n"
		<< "----------------------------------------------------------------------------\n";

	int totalDrink = 0, totalStep = 0, totalSleep = 0, dayFilled = 0;

	for (int i = 0; i < 7; i++) {
		if (dayData.drinkCount[i] != 0 || dayData.stepCount[i] != 0
		    || dayData.sleepCount[i] != 0) {
			dayFilled++;
		}
		std::cout << "\t" << i + 1 << "\t|\t" << dayData.drinkCount[i]
			  << "\t|\t" << dayData.stepCount[i] << "\t\t|\t"
			  << dayData.sleepCount[i] << "\n";

		totalDrink += dayData.drinkCount[i];
		totalStep += dayData.stepCount[i];
		totalSleep += dayData.sleepCount[i];
	}

	if (dayFilled > 0) {
		std::cout << "\nRata - Rata:\n"
			  << "- Air     : " << std::fixed
			  << std::setprecision(1)
			  << static_cast<float>(totalDrink) / dayFilled
			  << " gelas/hari\n"
			  << "- Langkah : "
			  << static_cast<float>(totalStep) / dayFilled
			  << " langkah/hari\n"
			  << "- Tidur   : "
			  << static_cast<float>(totalSleep) / dayFilled
			  << " jam/hari\n\n";
	} else {
		std::cout << "\nData minggu ini belum di isi.\n";
	}
}

void consultMenu(DayData dayData)
{

}

void resetData(int drinkCount[7], int stepCount[7], int sleepCount[7])
{

	for (int i = 0; i < 7; i++) {
		drinkCount[i] = stepCount[i] = sleepCount[i] = 0;
	}
	std::cout << "Semua data berhasil direset\n";
}

int main()
{
	DayData dayData = DayData{{0}, {0}, {0}};

	int optionSelect;

	while (true) {
		std::cout << "\n==== Mini health tracker ====\n"
			  << "1. Input data hari ini\n"
			  << "2. Lihat statistik mingguan\n"
			  << "3. Cek rekomendasi kesehatan\n"
			  << "4. Reset data\n"
			  << "5. Keluar\n";


		optionSelect = promptNumInput("Pilihan (1-5): ", 1, 5);
		switch (optionSelect) {
		case 1: {
			inputData(dayData.drinkCount, dayData.sleepCount,
				  dayData.stepCount);
			if (returnSelection()) {
				continue;
			} else {
				break;
			}
		}

		case 2: {
			weeklyStat(dayData);
			if (returnSelection()) {
				continue;
			} else {
				break;
			}
		}

		case 3: {
			consultMenu(dayData);
			if (returnSelection()) {
				continue;
			} else {
				break;
			}
		}

		case 4: {
			resetData(dayData.drinkCount, dayData.stepCount,
				  dayData.sleepCount);
			if (returnSelection()) {
				continue;
			} else {
				break;
			}
		}

		case 5:
			exitFunction();
		}

		return EXIT_SUCCESS;
	}

	return 0;
}
