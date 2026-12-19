#include <iostream>
#include<iomanip>
#include <cmath>
#include <stack>
#include<cstdlib>
#include <ctime>
#include <string>
using namespace std;

const int grupy = 3;
const int maxhisrec = 100;
int day = 0;
int hiscout = 0; //licznik dni do zapisania w histoeii
int his[maxhisrec+1][grupy]{
	his[0][0] = 80,
	his[0][1] = 10,
	his[0][2] = 10 };//historia symulacji
int noweInf[maxhisrec] = {};
int noweRec[maxhisrec] = {}; //nowe infekcje i ozdrowienia
int popBHIS[maxhisrec][grupy] = {};
int hisDay[maxhisrec] = {};
double infRHIS[maxhisrec] = {};
double recRHIS[maxhisrec] = {}; //okreslanie wszystkich tych wartosci jako 0


bool ConToInt(const string& text, int& result) { //zamiana tekstu na liczbe calkowita
	try {
		if (text == "-1"){ //to cos, bo po wprowadzeniu -1 z jakiegos powodu program uznawal ze jest blad
			result = -1;
			return true;
		}
		else {
			size_t pos = 0; //sprawdzanie czy rozmiar tekstu jest taki sam jak rozmiar liczby, jesli nie to znaczy ze wprowadzono cos innego niz liczbe
			result = stoi(text, &pos);
			if (pos != text.size()) {
				return false;
			}
		}
	}
	catch (...) {
		return true;
	}
}
bool ConToDou(const string& text, double& result) { //zamienianie tekstu na double
	try {
		size_t pos = 0;
		result = stod(text, &pos);//sprawdzanie czy rozmiar tekstu jest taki sam jak rozmiar liczby, jesli nie to znaczy ze wprowadzono cos innego niz liczbe
		if (pos != text.size() || !isfinite(result)) {
			cout << "Nie udalo sie" << endl;
			return false;
		}
	}
	catch (...) {
		return true;
	}
}
void showPop(int susSP, int infSP, int recSP) { //dane na dzien 0 i wyswietlanie ich
	cout << "Dzien: " << day << "\nMozliwi do zakazenia: " << susSP << "\nChorzy: " << infSP << "\nWyleczeni: " << recSP << "\nRazem: " << susSP + infSP + recSP << endl;
}
int simDay(int& susSD, int& infSD, int& recSD, double& infRSD, double& recRSD) { //symulacja dnia kolejnego SD-symulator dnia
		noweInf[0] = 0;
		noweRec[0] = 0;
		infRHIS[0] = 0.2;
		recRHIS[0] = 0.1;
		if (day >= 0) { //by zapamietywalo dane na kazdy dzien 
			int NoweRec = floor(infSD * recRSD);
			int NoweInf = floor(infSD * infRSD);
			infSD = infSD + NoweInf - NoweRec;
			recSD = recSD + NoweRec;
			susSD = susSD - NoweInf; //deafultowe wzory na kazdy kolejny dzien symukacji

			day = day + 1;
			if (hiscout < maxhisrec) { //jesli hiscout jest mniejsze od maksymalnej wielkosci historii to zapisz
				hiscout = hiscout + 1;
				his[hiscout][0] = susSD; //zachowuje ilosc potencjalow, infekcji i wyleczonych 
				his[hiscout][1] = infSD;
				his[hiscout][2] = recSD;
				infRHIS[hiscout] = infRSD; //zachowuje procent szansy na zachorowanie danego dnia
				recRHIS[hiscout] = recRSD; //zachowuje procent szansy na wyzdrowienie danego dnia
				noweRec[hiscout] = floor(his[hiscout - 1][1] * recRHIS[hiscout]); //nowi uzdrowieni danego dnia
				noweInf[hiscout] = floor(his[hiscout-1][1]*infRHIS[hiscout]); // nowe infekcje danego dnia
				popBHIS[hiscout][0] = his[hiscout - 1][0];//zachowuje dane z dnia poprzedniego na temat potencjaklnych
				popBHIS[hiscout][1] = his[hiscout - 1][1];//zachowuje dane z dnia poprzedniego na temat infekcji
				popBHIS[hiscout][2] = his[hiscout - 1][2]; //zachowuje dane z dnia poprzedniego na temat wyleczen

			}
			else { //jesli hiscout jest wieksze od maksymalnej wielkosci historii to nie zapisuj danych i wyswietl to
				cout << "\nUWAGA! Dzien zostanie zasymulowany, ale NIE BEDZIE dodany do historii. \nHistoria jest pelna, usun dane by stworzyc miejsce na nowe\n" << endl;
			}

		}
		cout << "Dzien: " << floor(day) << "\nMozliwi do zakazenia: " << floor(susSD) << "\nChorzy: " << floor(infSD) << "\nWyleczeni: " << floor(recSD) << "\nRazem: " <<
			floor(susSD) + floor(infSD) + floor(recSD) << endl; //wyslwietlanie danych po symulacji dnia

		return day, susSD, infSD, recSD; //zwrot danych, by przy kolejnej symulacji uzyto tych z poprzedniego dnia, a nie z dnua 0
}
bool checkPop(int susCHE, int infCHE, int recCHE) { //sprawdzenie czy cos sie nie zepsulo w trakcie
	if ((susCHE < 0) || (infCHE < 0) || (recCHE < 0)) {
		cout << "Symulacja jest nieprawidlowa" << endl;
		return false;
	}
	else { return true; }
	if (susCHE + infCHE + recCHE != 100) {
		cout << "Symulacja jest nieprawidlowa" << endl;
		return false;
	}
	else { return true; }
}
void historia() {
	cout << "No." << setw(12) << "Dzien" << setw(5) << "P" << setw(10) << "I" << setw(10) << "R" << setw(17) << "N. inf." << setw(10) << "N. wyz." << setw(10) << "Ws. inf" << setw(10) << "Ws. wyz" << endl;
	cout << "-" << setw(10) << "0" << setw(10) << "80" << setw(10) << "10" << setw(10) << "10" << setw(10) << noweInf[0] << setw(10) << noweRec[0] << setw(12) << infRHIS[0] << setw(10) << recRHIS[0] << endl;
	for (int i = 1; i <= hiscout; i++) {
		cout << i << setw(10) << i << setw(10) << his[i][0] << setw(10) << his[i][1] << setw(10) << his[i][2] << setw(10) << noweInf[i] << setw(10) << noweRec[i] << setw(12) << infRHIS[i] << setw(10) << recRHIS[i] << endl;
	} //wyswietlanie historii symulacji

}
void hisop1() {
	cout << "No." << setw(12) << "Dzien" << setw(5) << "P" << setw(10) << "I" << setw(10) << "R" << setw(17) << "N. inf." << setw(10) << "N. wyz." << setw(10) << "Ws. inf" << setw(10) << "Ws. wyz" << endl;
	for (int i = 1; i <= hiscout; i++) {
		if (noweInf[i] > 0) { //jesli w dniu pojawily sie nowe infekcje to wyswiettk te dni
			cout << i << setw(10) << i << setw(10) << his[i][0] << setw(10) << his[i][1] << setw(10) << his[i][2] << setw(10) << noweInf[i] << setw(10) << noweRec[i] << setw(12) << infRHIS[i] << setw(10) << recRHIS[i] << endl;
		}
	}
	for (int i = 1; i <= hiscout; i++) {
		if (noweInf[i] == 0) { //jesli w przeciaf wszystkuch dni nie pojawily sie nowe infekcje to wyswietl to
			cout << "Brak danych do wyswietlenia" << endl;
			break;
			}
		}
	}
void hisop2() {
	cout << "No." << setw(12) << "Dzien" << setw(5) << "P" << setw(10) << "I" << setw(10) << "R" << setw(17) << "N. inf." << setw(10) << "N. wyz." << setw(10) << "Ws. inf" << setw(10) << "Ws. wyz" << endl;
	for (int i = 1; i <= hiscout; i++) {
		if (noweRec[i] > 0) { //jesli w przeciagu dni pojawily sie niwe wyzdrowienia to wyswietl to
			cout << i << setw(10) << i << setw(10) << his[i][0] << setw(10) << his[i][1] << setw(10) << his[i][2] << setw(10) << noweInf[i] << setw(10) << noweRec[i] << setw(12) << infRHIS[i] << setw(10) << recRHIS[i] << endl;
		}
	}
	for (int i = 1; i <= hiscout; i++) { 
		if (noweRec[i] == 0) { //jesli w przeciaf wszystkuch dni nie pojawily sie nowe wyzdrowienia to wyswietl to
			cout << "Brak danych do wyswietlenia" << endl;
			break;
		}
	}
}
void hisop3() {
	cout << "No." << setw(12) << "Dzien" << setw(5) << "P" << setw(10) << "I" << setw(10) << "R" << setw(17) << "N. inf." << setw(10) << "N. wyz." << setw(10) << "Ws. inf" << setw(10) << "Ws. wyz" << endl;
	for (int i = 1; i <= hiscout; i++) {
		if ((noweInf[i] == 0) || (noweRec[i] == 0)) {
			cout << i << setw(10) << i << setw(10) << his[i][0] << setw(10) << his[i][1] << setw(10) << his[i][2] << setw(10) << noweInf[i] << setw(10) << noweRec[i] << setw(12) << infRHIS[i] << setw(10) << recRHIS[i] << endl;
		}
	}
	for (int i = 1; i <= hiscout; i++) {
		if (noweInf[i] > 0 && noweRec[i] > 0) { //jesli w przeciaf wszystkuch dni nie pojawily sie nowe infekcje i wyzdrowienia to wyswietl to
			cout << "Brak danych do wyswietlenia" << endl;
			break;
		}
	}
}
void usuwanie() {
	int ele;
	string element;
	if (hiscout == 0) { //jesli nie ma zadnych danych w historii to wyswietl to funkcja sie nie wykona i wyswietli to
		cout << "Brak rekordow do usuniecia" << endl;
	}
	else {
		historia();
		cout << "Ktory element chcesz usunac?" << endl;
		getline(cin, element);
		ConToInt(element, ele);
		if (ele <= 0) { //jesli element jest mniejesy lub rowny 0 wyswietl to
			cout << "Nie ma czego usuwac" << endl;
		}
		else if (ele > hiscout) { //jesli element ktory zostal wybrany jest wiekzy od mozliwych elementow do wybrania to tez funkcja sie nie wykona
			cout << "Nie mozna przeprowadzic takiej opepacji" << endl;
		}
		else if (ele > 0 || ele <= hiscout) {  //jeslli element jest wiekszy od 0 i mniejszy lub rowny hiscout to funkcja sie wykona i usunie wybrany element
			for (int i = ele; i <= hiscout; i++) {
				his[i][0] = his[i + 1][0]; //przesuniecie danych w tablicach
				his[i][1] = his[i + 1][1];
				his[i][2] = his[i + 1][2];
				noweInf[i] = noweInf[i + 1];
				noweRec[i] = noweRec[i + 1];
				infRHIS[i] = infRHIS[i + 1];
				recRHIS[i] = recRHIS[i + 1];
			}
			his[hiscout][0] = {}; //usuniecie ostatniej danej, by mozna bylo ja wprowadzic na nowo;
			his[hiscout][1] = {};
			his[hiscout][2] = {};
			noweInf[hiscout] = {};
			noweRec[hiscout] = {};
			infRHIS[hiscout] = {};
			recRHIS[hiscout] = {};
			day = day - 1; //cofniecie do dnia poprzedniego by zapisano nowe dane
			hiscout = hiscout - 1;
			cout << "Nowe dane " << endl;
			historia();
		}
		}
	}
void modyfikacja() {
	int rekord;
	string rek, infe, rece;
	double infW, recW;
	if (hiscout == 0) { //jesli nie ma zadnych danych w historii to wyswietl to funkcja sie nie wykona 
		cout << "Historia jest pusta, nie ma co modyfikowac" << endl;
	}
	else {
		historia();
		cout << "Jaki rekord chcesz zmodyfikowac?" << endl;
		getline(cin, rek);
		ConToInt(rek, rekord);
		if (rekord <= hiscout && rekord > 0) {
			cout << "Podaj parametr infekcji" << endl;
			getline(cin, infe);
			ConToDou(infe, infW);
			if ((infW < 0) || (infW > 1)) {
				cout << "Nie mozna zmienic tak parametru" << endl; //jesli patametr jest mniejszy od 0 lub wiekszy od 1 to wyswietli sie to i funkcja sie nie zrobi
			}
			else {
				cout << "Podaj parametr wyzdrowien" << endl;
				getline(cin, rece);
				ConToDou(rece, recW);
				if ((recW < 0) || (recW > 1)) { //to samo ale z wyzdrowieniami
					cout << "Nie mozna zmienic tak parametru" << endl;
				}
				else {
					cout << "Zmiany przebiegły pomyślnie" << endl;
					int NoweRec = floor(his[rekord - 1][1] * recW); //te same obliczenia co w symulacji dnia, by zmienic dane w dniu wyznaczonum
					int NoweInf = floor(his[rekord - 1][1] * infW);
					his[rekord][1] = his[rekord - 1][1] + NoweInf - NoweRec;
					his[rekord][2] = his[rekord - 1][2] + NoweRec;
					his[rekord][0] = his[rekord - 1][0] - NoweInf;
					infRHIS[rekord] = infW;
					recRHIS[rekord] = recW;
					for (int i = rekord+1; i <= hiscout; i++) { //zmiana danych w kolejnych dniach
						int NoweRe = floor(his[i - 1][1] * recRHIS[i]);
						int NoweIn = floor(his[i - 1][1] * recRHIS[i]);
						his[i][1] = his[i - 1][1] + NoweIn - NoweRe;
						his[i][2] = his[i - 1][2] + NoweRe;
						his[i][0] = his[i - 1][0] - NoweIn;
						noweRec[i] = floor(his[i - 1][1] * recRHIS[i]);
						noweInf[i] = floor(his[i - 1][1] * infRHIS[i]);
						popBHIS[i][0] = his[i - 1][0];
						popBHIS[i][1] = his[i - 1][1];
						popBHIS[i][2] = his[i - 1][2];
						
					}
					cout << "Obecna historia: " << endl;
					historia();
				}
			}
		}
		else {
			cout << "Taki rekord nie istnieje" << endl; //jesli wybierze rekord nie beday w historii to wyswietli sie to i wroci do menu
		}
	}
	
}
void gambling(int& sus, int& inf, int& rec, double& infR, double& recR) { 
	srand(static_cast<unsigned int>(time(0))); //aby licznik hazaredu sie caly czas zmienial i zeby nie bylo deafultowo pierwszych wynrnych danych przez caly czas
	if (day > maxhisrec) {
		cout << "Historia jest pelna, nie mozna przeprowadzic symulacji" << endl;
	}
	else {
	int dni;
	string mamo;
	cout << "Ile dni chcesz zasymulowac?" << endl;
	getline(cin, mamo);
	ConToInt( mamo, dni);
	if (dni <= 0) {
		cout << "Liczba dni musi byc wieksza od zera" << endl;
		return;
	}
	int wolnesloty = maxhisrec - hiscout;
	int randPro1, randPro2; 
	double randRat1, randRat2; 

		if (dni > wolnesloty) {
			cout << "Nie ma wystarczajacej ilosci miejsc. Czy przeprowadzic symulacje dla " << wolnesloty << " dostepnych? (t/n)" << endl; //lowkey samo sie tlumaczy
			string odp;
			getline(cin, odp);
			if (odp == "t") {
				for (int i = 0; i < wolnesloty; i++) {
					randPro1 = rand() % 101, randPro2 = rand() % 101;//losowanie wartosci od 1 do 100
					randRat1 = static_cast<double>(randPro1) / 100.0, randRat2 = static_cast<double>(randPro2) / 100.0;//tworzenie z wylosowanych wartosci procentow
					simDay(sus, inf, rec, randRat1, randRat2); //uzywamy sus inf itp zamiast his[hiscout][1] badz podobnych, bo i tak w symulacji sa one sapisywane w tablicy, a nawet jesli nie zrobimy tego
					//w formie sus tylko tablica to nastpne manualne wywolanie dnia wezmie dane sprzed hazardu, a nie z dnia poprzedniego 
					if (checkPop(sus, inf, rec) == false) {
						break;
					}
				}
				cout << "Stan obecny: " << endl;
				historia();
				infR = infRHIS[maxhisrec - wolnesloty]; //zwrocenie wartosciom szansy na infekcje i wyzdroweiebue danych sprzed symulacji
				recR = recRHIS[maxhisrec - wolnesloty];
			}
			else if (odp == "n") {
				cout << "Anulowanie i przejscie do menu..." << endl;
			}
			else {
				cout << "Niepoprawna odpowiedz. Przejscie do menu..." << endl;
			}
		}
		else if (wolnesloty == 0) {
			cout << "Brak wolnych miejsc do przeprowadzenia symulacji" << endl;
		}
		else {
			for (int i = 0; i < dni; i++) { //ta sama funcja, ale wykonuje sie jesli liczba dni jest mniejsza od wolnych slotow w historii
				randPro1 = rand() % 101, randPro2 = rand() % 101;//losowanie wartosci od 1 do 100
				randRat1 = static_cast<double>(randPro1) / 100.0, randRat2 = static_cast<double>(randPro2) / 100.0;//tworzenie z wylosowanych wartosci procentow
				simDay(sus, inf, rec, randRat1, randRat2);
				if (checkPop(sus, inf, rec) == false) {
					break;
				}
			}
			cout << "Stan obecny: " << endl;
			historia();
			infR = infRHIS[maxhisrec-wolnesloty]; //to samo co wyzej
			recR = recRHIS[maxhisrec-wolnesloty];

		}
	}

}

int main() {
	int sus, inf, rec; //deklaracja stanu ludnosci, gdzie sus to mozliwy do infekcji, inf to chory, rec to wyzdrowialy, a day to obecny dzien
	sus = 80;
	inf = 10;
	rec = 10;
	double infR, recR; //szanda na zarazenie i szansa na wyleczenie
	infR = 0.20;
	recR = 0.10;
	showPop(sus, inf, rec);

	string opcja;
	int res1;
	string opcja2;
	int res2;
	string infekcje, wyzdrowienia;
	double infR2, recR2; //ustanalnie danych do dalszychzmiany wartosci 
menu: //etykieta skokowa, nie wiem dlaczego robie to tym a nie petla, po ptostu to wydaje sie mi byc bardziej instynktowne :P
	cout << "\n===Symulator Epidemii===" << endl;
	cout << "1. Symuluj dzien kolejny" << endl;
	cout << "2. Zmien parametry modelu" << endl;
	cout << "3. Wyswietl historie" << endl;
	cout << "4. Usun historie" << endl;
	cout << "5. Modyfikuj historie" << endl;
	cout << "6. Losowo symuluj dni" << endl;
	cout << "-1.Wyjscie" << endl;
	cout << "Wybierz opcje: " << endl;
	getline(cin, opcja);
	if (ConToInt(opcja, res1) == true) { //zmiana tekstu na int
		switch (res1) {
		case 1: //symulacja dnia kolejnego
			simDay(sus, inf, rec, infR, recR);
			if (checkPop(sus, inf, rec) == false) { //sprawdzenie czy wszystko gra
				break;
			}
		goto menu;
		case 2: //zmiana wspolczynnikow
			cout << "Podaj wspolczynnik zarazenia (0-1): " << endl;
			getline(cin, infekcje);
			if (ConToDou(infekcje, infR2) == false) {
				goto menu;
			}
			else {
				cout << "Podaj wspolczynnik uleczalnosci (0-1): " << endl;
				getline(cin, wyzdrowienia);
				if (ConToDou(wyzdrowienia, recR2) == false) {
					goto menu;
				}
				else {
					if ((recR2 < 0) || (recR2 > 1) || (infR2 < 0) || (infR2 > 1)) {
						cout << "Nie ma mozliwosci tej zmiany" << endl;
					}
					else {
						recR = recR2; //zmiana wartosci zmiennych
						infR = infR2;
						cout << "Zmiana przeprowadzona pomyslnie" << endl;
					}
				}
			}

			goto menu;
		case 3: //wyswietlanie historii i opcje jej wyswietlania
			cout << "===Filtr historii===\n1.Pokaz dni z nowymi infekcjami\n2.Pokaz dni z nowymi wydrowieniami" << endl;
			cout << "3.Pokaz dni podczas ktorych nie zaszly zadne zmiany\n4.Pokaz cala historie \nWybierz opcje:" << endl;
			getline(cin, opcja2);
			ConToInt(opcja2, res2);
			switch (res2) {
			case 1:
				hisop1();
				goto menu;
				break;
			case 2:
				hisop2();
				goto menu;
				break;
			case 3:
				hisop3();
				goto menu;
				break;
			case 4:
				historia();
				goto menu;
				break;
			}
		case 4:
			usuwanie();
			goto menu;
			break;
		case 5:
			modyfikacja();
			goto menu;
			break;
		case 6: 
			gambling(sus, inf, rec, infR, recR);
			goto menu;
			break;
		case -1:
			cout << "Wychodzenie..." << endl;
			break; //zamykanie programu

		default:
			cout << "Nie ma takiej opcji" << endl;
			goto menu; //funkcja skokowa w celu powrotu do menu
		}
	}
	else {
		cout << "Nie ma takiej opcji" << endl; //gdy wpisze cos innego niz liczbe to wyswietli sie to i powrot do menu
		goto menu; //funkcja skokowa w celu powrotu do menu

	}


}
