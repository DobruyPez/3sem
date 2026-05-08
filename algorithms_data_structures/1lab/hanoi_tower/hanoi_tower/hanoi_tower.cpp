// Ханойские башни
#include <iostream>
#include <chrono>

using namespace std;

void hanoi_towers(int size, int from, int to, int buf_peg)
//quantity-число колец, from-начальное положение колец(1-3),to-конечное положение колец(1-3)
{//buf_peg - промежуточный колышек(1-3)
	if (size >= 1)
	{
		hanoi_towers(size - 1, from, buf_peg, to);

		cout << "Переместить диск " << size << " c " << from << " на " << to << " стержень" << endl;

		hanoi_towers(size - 1, buf_peg, to, from);
	}
}

int main()
{
	setlocale(LC_ALL, "rus");
	int start_peg = 1, destination_peg, buffer_peg = 2, plate_quantity;
	while (true) {
		cout << "Номер первого столбика:" << endl;
		cin >> start_peg;
		if (cin.get() != (int)'\n') {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			cin.clear();
			cin.ignore(32767, '\n');
			continue;
		}
		cout << "Номер конечного столбика:" << endl;
		cin >> destination_peg;
		if (cin.get() != (int)'\n') {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			cin.clear();
			cin.ignore(32767, '\n');
			continue;
		}
		cout << "Номер промежуточного столбика:" << endl;
		cin >> buffer_peg;
		if (cin.get() != (int)'\n') {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			cin.clear();
			cin.ignore(32767, '\n');
			continue;
		}
		cout << "Количество дисков(они распределены по колышку сверху вниз 1->n):" << endl;
		cin >> plate_quantity;
		if (cin.get() != (int)'\n') {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			cin.clear();
			cin.ignore(32767, '\n');
			continue;
		}
		else if (plate_quantity <= 0 || plate_quantity > 1000) {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			continue;
		}
		if (start_peg == destination_peg || start_peg == buffer_peg || buffer_peg == destination_peg) {
			cout << "Данные введены неверно, попробуйте ещё раз\n" << endl;
			continue;
		}
		else {
			auto start = chrono::high_resolution_clock::now();
			hanoi_towers(plate_quantity + 1, start_peg, destination_peg, buffer_peg);
			auto end = chrono::high_resolution_clock::now();
			auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
			cout << "Время выполнения: " << duration.count() << " микросекунд" << endl;
			break;
		}
	}
	cout << "количество ходов: " << pow(2, plate_quantity) - 1;
	
	return 0;
}