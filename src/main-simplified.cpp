#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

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


	float averageDrink = static_cast<float>(totalDrink) / dayFilled;
	float averageStep = static_cast<float>(totalStep) / dayFilled;
	float averageSleep = static_cast<float>(totalSleep) / dayFilled;


	if (dayFilled > 0) {
		std::cout << "\nRata - Rata:\n"
			  << "- Air\t\t: " << std::fixed << std::setprecision(1)
			  << averageDrink << " gelas/hari\n"
			  << "- Langkah\t: " << averageStep << " langkah/hari\n"
			  << "- Tidur\t\t: " << averageSleep << " jam/hari\n\n";
	} else {
		std::cout << "\nData minggu ini belum di isi.\n";
	}
}

void consultMenu(DayData dayData)
{
	int recommendedDrink = 8, recommendedStep = 5000, recommendedSleep = 8;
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


	float averageDrink = static_cast<float>(totalDrink) / dayFilled;
	float averageStep = static_cast<float>(totalStep) / dayFilled;
	float averageSleep = static_cast<float>(totalSleep) / dayFilled;


	std::string drinkConsult;
	if (averageDrink < recommendedDrink) {
		drinkConsult = "Kurang ";
		drinkConsult += std::to_string(recommendedDrink - averageDrink);
	} else if (averageDrink > recommendedDrink) {
		drinkConsult = "Kelebihan ";
		drinkConsult += std::to_string(averageDrink - recommendedDrink);
	} else {
		drinkConsult = "Cukup baik";
	}


	std::string stepConsult;
	if (averageStep < recommendedStep) {
		stepConsult = "Kurang ";
		stepConsult += std::to_string(recommendedStep - averageStep);
	} else if (averageStep > recommendedStep) {
		stepConsult = "Kelebihan ";
		stepConsult += std::to_string(averageStep - recommendedStep);
	} else {
		stepConsult = "Cukup baik";
	}


	std::string sleepConsult;
	if (averageSleep < recommendedSleep - 1) {
		sleepConsult = "Kurang ";
		sleepConsult +=
			std::to_string((recommendedSleep - 1) - averageSleep);
	} else if (averageSleep > recommendedSleep + 1) {
		sleepConsult = "Kelebihan ";
		sleepConsult += std::to_string(averageSleep - recommendedSleep);
	} else {
		sleepConsult = "Cukup baik";
	}

	clrscrn();
	std::cout << "======= Rekomendasi =======\n"
		  << "1. Air minum: \n"
		  << "\tTarget: " << recommendedDrink << "gelas/hari\n"
		  << "\tAnda: " << averageDrink << "gelas/hari\n"
		  << "\tStatus: " << drinkConsult << " gelas\n"
		  << "2. Aktivitas: \n"
		  << "\tTarget: " << recommendedStep << "langkah/hari\n"
		  << "\tAnda: " << averageStep << "langkah/hari\n"
		  << "\tStatus: " << stepConsult << " langkah\n"
		  << "3. Tidur: \n"
		  << "\tTarget: " << recommendedSleep - 1 << "-"
		  << recommendedSleep + 1 << "jam/hari\n"
		  << "\tAnda: " << averageSleep << "jam/hari\n"
		  << "\tStatus: " << sleepConsult << " jam\n\n";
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
