#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>
#include <unordered_set>

//================= Учетные записи персонала ================

size_t userSize = 2;
size_t staffCount = 1;
std::string userStatus[3]{ "Старший администратор", "Администратор", "Консультант" };
std::string* loginArr = new std::string[userSize]{ "admin", "user" };
std::string* passArr = new std::string[userSize]{ "admin123", "user123" };
std::string* statusArr = new std::string[userSize]{ userStatus[0], userStatus[2] };
double* salseArr = new double[userSize] {0.0, 0.0};
unsigned int* userIdArr = new unsigned int[userSize] {1, 2};
unsigned int currentID = 0;
std::string currentStatus;

void ChangeUserAccounts();
void ShowUsers(int mode = 0);
void AddNewUser();
void ChangePass();
void DeleteUser();

//====================================================
// //====================== Склад =========================
size_t storageSize = 0;
size_t maxItemSize = 299;
unsigned int* idArr = nullptr;
std::string* nameArr = nullptr;
double* priceArr = nullptr;
unsigned int* countArr = nullptr;
bool isStorageCreate = false;
void CreateStorage();
void CreateNewStorage();
void ShowStorage(int mode = 0);
void AddStorageItem();
void RemoveStorageItem();
void ChengePrice();
void ChangeStorage();
void AddNewItem();
void ChengeName();
void DeleteItem();
//=====================================================
//===================== Служебные функции ======================

std::unordered_set<char> spesialSymbols;
std::unordered_set<char> passSymbols;
bool isPassSetCreated = false;
bool isSetCreated = false;

void Start();
void CreateStorage();
void Getline(std::string& str);
void SwohSuperAgminMenu();
void SetSpesialSymbols();
void SetPassSymbols();
void ShowIncome();
void ShowAdminMenu();
void ShowUserMenu();
bool CheckPass(const std::string& str);
bool Login();
bool IsNumber(std::string& str);
bool CheckLogin(const std::string& str);
bool Logout();
inline void Getline(std::string& str);
inline void Err();

//======================================================

//====================== Продажа товаров =======================

size_t checkSize = 0;
int* idArrCheck;
std::string* nameArrCheck;
unsigned int* countArrCheck;
double* priceArrCheck;
double* totalPriceArrCheck;

double cashIncome = 0;
double bankIncome = 0.0;
double cash = 100000 + rand() % 100000;

void Selling();
void CheckArrPushback();
void PrintCheck(double& totalSum);
void StorageReturner();

//======================================================

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	srand(time(NULL));

	Start();

	delete[]loginArr, passArr, statusArr, salseArr, userIdArr;

	if (isStorageCreate)
	{
		delete[]idArr, nameArr, countArr, priceArr;
	}

	return 0;
}

template<typename ArrType>
void FillArr(ArrType* dynamicArr, ArrType* staticArr, size_t arraySize) {
	for (size_t i = 0; i < arraySize; i++)
	{
		dynamicArr[i] = staticArr[i];
	}
}

bool IsNumber(std::string& str) {
	if (str.size() <= 0 || str.size() >= 10)
	{
		std::cout << "Некорректный ввод\n";
		std::cout << "Ошибка размера числа: от 1 до 9 символов включительно\n\n";
		Sleep(1500);
		return false;
	}
	for (size_t i = 0; i < str.size(); i++)
	{
		if (!std::isdigit(str[i]))
		{
			std::cout << "Некорректный ввод\n";
			std::cout << "Ошибка размера числа: введенные данные не являются числом\n\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}

void Getline(std::string& str) {
	std::getline(std::cin, str, '\n');
}

bool CheckLogin(const std::string& str) {
	if (str.size() < 5 || str.size() >= 20)
	{
		std::cout << "Недопустимая длина логина! От 5 до 20\n";
		Sleep(1500);
		return false;
	}

	for (char sym : str)
	{
		if (!spesialSymbols.count(sym))
		{
			std::cout << "Некорректный символ в логине!\n";
			Sleep(1500);
			return false;
		}
	}

	for (size_t i = 0; i < userSize; i++)
	{
		if (str == loginArr[i])
		{
			std::cout << "Имя уже занято!\n\n";
			Sleep(1500);
			return false;
		}
	}

	return true;
}

bool Logout() {
	std::string choose;
	while (true)
	{
		system("cls");
		std::cout << "Для подтверждения выхода введите ваш пароль или \"exit\" для возврата -> ";
		Getline(choose);
		if (choose == "exit")
		{
			system("cls");
			return false;
		}
		else if (choose == passArr[currentID - 1] || choose == passArr[0])
		{
			system("cls");
			return true;
		}
		else
		{
			Err();
		}
	}
}

void SetSpesialSymbols() {
	for (char i = '0'; i <= '9'; i++)
	{
		spesialSymbols.insert(i);
	}

	for (char i = 'A'; i <= 'Z'; i++)
	{
		spesialSymbols.insert(i);
	}

	for (char i = 'a'; i <= 'z'; i++)
	{
		spesialSymbols.insert(i);
	}
	isSetCreated = true;
}

void SetPassSymbols() {
	for (char i = '!'; i <= '&'; i++)
	{
		passSymbols.insert(i);
	}

	for (char i = '('; i <= '+'; i++)
	{
		passSymbols.insert(i);
	}

	for (char i = '.'; i <= '~'; i++)
	{
		passSymbols.insert(i);
	}
	isPassSetCreated = true;
}

void ShowIncome() {
	system("cls");
	std::cout << "Текущая выручка за смену:\n\n";
	std::cout << "Наличные расчеты -> " << cashIncome;
	std::cout << "Безналичные расчеты -> " << bankIncome;
	std::cout << "Общая сумма -> " << cashIncome + bankIncome;
	std::cout << "Ваши личные продажи -> " << salseArr[currentID] << "\n\n";

	system("pause");
	system("cls");
}

void ShowAdminMenu() {
	system("cls");

	std::string choose;

	while (true)
	{
		std::cout << "1 - Начать продажу товаров\n";
		std::cout << "2 - Показать ассортимент\n";
		std::cout << "3 - Пополнить запасы\n";
		std::cout << "4 - Списать товар\n";
		std::cout << "5 - Управление ассортиментом\n";
		std::cout << "6 - Управление персоналом\n";
		std::cout << "7 - Финансовый отчет\n";
		std::cout << "0 - Завершить рабочую смену\n";
		std::cout << "Выбор -> ";
		Getline(choose);

		if (choose == "1" && storageSize > 0)
		{
			Selling();
		}
		else if (choose == "2" && storageSize > 0)
		{
			ShowStorage();
		}
		else if (choose == "3" && storageSize > 0)
		{
			AddStorageItem();
		}
		else if (choose == "4" && storageSize > 0)
		{
			RemoveStorageItem();
		}
		else if (choose == "5")
		{
			ChangeStorage();
		}
		else if (choose == "6")
		{
			ChangeUserAccounts();
		}
		else if (choose == "7")
		{
			ShowIncome();
		}
		else if (choose == "0")
		{
			if (Logout() == true)
			{
				break;
			}
			system("cls");
		}
		else
		{
			Err();
		}
	}
}
void ShowUserMenu()
{
	system("cls");

	std::string choose;

	while (true)
	{
		std::cout << "1 - Оформить продажу\n";
		std::cout << "2 - Просмотр товаров\n";
		std::cout << "3 - Отчет по продажам\n";
		std::cout << "0 - Закрыть смену\n";
		std::cout << "Выбор -> ";
		Getline(choose);

		if (choose == "1" && storageSize > 0)
		{
			Selling();
		}
		else if (choose == "2" && storageSize > 0)
		{
			ShowStorage();
		}
		else if (choose == "3" && storageSize > 0)
		{
			AddStorageItem();
		}
		else if (choose == "0")
		{
			if (Logout() == true)
			{
				break;
			}
			system("cls");
		}
		else
		{
			Err();
		}
	}
}

bool CheckPass(const std::string& str) {
	if (str.size() < 8 || str.size() > 30)
	{
		std::cout << "Ошибка длины пароля\n";
		Sleep(1500);
		return false;
	}

	int numCount = 0, sumCount = 0;

	std::unordered_set<char> specialPassSym{ '!', '@', '#', '%', '$', '^', '&', '*', '(', ')', '_', '-', '=',
	'+', '/', '?', '|', '\\', '\"', '\'', ',', '.', '<', '>', '~', '`', ':', ';', '{', '}', '[', ']' };

	for (char sym : str)
	{
		if (!passSymbols.count(sym))
		{
			std::cout << "Некорректный ввод\n";
			Sleep(1500);
			return false;
		}

		if (std::isdigit(sym))
		{
			numCount++;
		}

		if (specialPassSym.count(sym))
		{
			sumCount++;
		}
	}

	if (numCount > 2 && sumCount > 2)
	{
		return true;
	}
	else
	{
		std::cout << "Минимум 3 символа и 3 цифры";
		return false;
	}
}

void Start() {
	std::cout << "\n\n\n\t\t\t Добро пожаловать в магазин стоматологических товаров 'Белые Зубки'!\n\n\n";

	std::string choose;

	if (Login())
	{
		system("cls");
		if (currentStatus == userStatus[0])
		{
			while (true)
			{
				std::cout << "Выберите тип базы товаров..\n1 - Стандартный ассортимент\n2 - Создать новую базу\nВыбор -> ";
				Getline(choose);
				if (choose == "1")
				{
					if (isStorageCreate == false)
					{
						CreateStorage();
					}
					system("cls");
					SwohSuperAgminMenu();
					break;
				}
				else if (choose == "2")
				{
					if (isStorageCreate == false)
					{
						CreateNewStorage();
					}
					system("cls");
					SwohSuperAgminMenu();
					break;
				}
				else
				{
					Err();
				}
			}
		}
		else if (currentStatus == userStatus[1])
		{
			if (isStorageCreate == false)
			{
				CreateStorage();
			}
			ShowAdminMenu();
		}
		else if (currentStatus == userStatus[2])
		{
			if (isStorageCreate == false)
			{
				CreateStorage();
			}
			ShowUserMenu();
		}
	}
	else
	{
		system("cls");
		std::cout << "Общая выручка за смену -> " << cashIncome + bankIncome;
		std::cout << "\n\n\nЗавершение работы системы\n";
		Sleep(2000);
		system("cls");
	}
}

void Err() {
	std::cout << "Некорректный ввод!\n";
	Sleep(1500);
	system("cls");
}

void Selling() {
	std::string chooseId, chooseCount, chooseMoney, choose;
	unsigned int id = 0, count = 0, index = -1;
	double money = 0.0, totalSum = 0.0;
	bool isFirst = false;
	checkSize = 0;

	while (true)
	{
		ShowStorage();

		std::cout << "\nВведите ID стоматологического товара для покупки или \"exit\" для завершения -> ";
		Getline(chooseId);
		if (chooseId == "exit")
		{
			system("cls");

			if (isFirst == false)
			{
				std::cout << "Выход без совершения покупок\n";
				Sleep(1500);
				break;
			}

			PrintCheck(totalSum);

			std::cout << "\nПодтвердить оформление заказа?\n1 - Да\t2 - Нет\t3 - Отмена\nВыбор -> ";
			Getline(choose);

			if (choose == "1")
			{
				while (true)
				{
					system("cls");

					std::cout << "Выберите способ оплаты\n1 - Наличными\t2 - Банковской картой\nВыбор -> ";
					Getline(choose);
					if (choose == "1")
					{
						std::cout << "Введите сумму наличных -> ";
						Getline(chooseMoney);
						if (IsNumber(chooseMoney))
						{
							money = std::stod(chooseMoney);
							if (money < totalSum)
							{
								std::cout << "Недостаточно денег!\n";
								Sleep(1500);
								continue;
							}
							else if (money - totalSum > cash)
							{
								std::cout << "Нет возможности дать сдачи. Повторите попытку!\n";
								Sleep(1500);
								continue;
							}
							else
							{
								std::cout << "Внесенная сумма -> " << money << "\n";
								Sleep(1500);
								std::cout << "Оплата принята. Сдача -> " << money - totalSum << " рублей\n";
								Sleep(1500);
								cash += totalSum;
								cash -= money - totalSum;
								cashIncome += totalSum;
								salseArr[currentID] += totalSum;
								system("cls");
								break;
							}
						}
					}
					else if (choose == "2")
					{
						std::cout << "Приложите банковскую карту\n\n";
						Sleep(1500);
						if (rand() % 10 + 1 <= 2)
						{
							for (size_t i = 0; i < 5; i++)
							{
								std::cout << i + 1 << "\t";
								Sleep(500);
							}
							std::cout << "\nСоединение не установлено. Повторите попытку\n";
							Sleep(1500);
						}
						else
						{
							for (size_t i = 0; i < 5; i++)
							{
								std::cout << i + 1 << "\t";
								Sleep(500);
							}
							std::cout << "\nОплата прошла успешно!\nСпасибо за покупку в 'Белые Зубки'!\n";
							bankIncome += totalSum;
							salseArr[currentID] += totalSum;
							system("cls");
							Sleep(1500);
						}
					}
					else if (choose == "begoogle")
					{
						std::cout << "Спасибо за покупку!\n";
						Sleep(1500);
						system("cls");
						break;
					}
					else
					{
						Err();
						continue;
					}
				}
			}
			else if (choose == "2")
			{
				continue;
			}
			else if (choose == "3")
			{
				std::cout << "Отмена текущей продажи!\n";
				StorageReturner();
				Sleep(1500);
				system("cls");
				return;
			}
			else
			{
				Err();
				continue;
			}

			delete[]idArrCheck;
			delete[]nameArrCheck;
			delete[]countArrCheck;
			delete[]priceArrCheck;
			delete[]totalPriceArrCheck;

			idArrCheck = nullptr;
			nameArrCheck = nullptr;
			countArrCheck = nullptr;
			priceArrCheck = nullptr;
			totalPriceArrCheck = nullptr;

			system("cls");

			break;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > storageSize - 1)
			{
				std::cout << "Ошибка ввода ID\n";
				Sleep(1500);
				continue;
			}
		}
		else
		{
			continue;
		}

		std::cout << "\nВведите количество товара или \"exit\" для выбора другого товара -> ";
		Getline(chooseCount);
		if (chooseCount == "exit")
		{
			std::cout << "Отмена выбора товара -> " << nameArr[id] << "\n\n";
			Sleep(1500);
			continue;
		}

		if (IsNumber(chooseCount))
		{
			id = std::stoi(chooseCount);
			if (count < 1 || count > countArr[id])
			{
				std::cout << "Ошибка количества! Максимум: " << countArr[id] << "\n\n";
				Sleep(1500);
				continue;
			}
		}
		else
		{
			continue;
		}

		CheckArrPushback();

		if (isFirst == false)
		{
			isFirst = true;
		}

		index++;
		idArrCheck[index] = idArr[id];
		nameArrCheck[index] = nameArr[id];
		priceArrCheck[index] = priceArr[id];
		countArrCheck[index] = count;
		totalPriceArrCheck[index] = count * priceArr[id];
		countArr[id] -= count;
		totalSum += totalPriceArrCheck[index];

		std::cout << "\nТовар добавлен в чек!\n\n";

		Sleep(1500);
	}
}

void CheckArrPushback() {
	checkSize++;
	int* idArrCheckTemp = new int[checkSize];
	std::string* nameArrCheckTemp = new std::string[checkSize];
	unsigned int* countArrCheckTemp = new unsigned int[checkSize];
	double* priceArrCheckTemp = new double[checkSize];
	double* totalPriceArrCheckTemp = new double[checkSize];

	FillArr(idArrCheckTemp, idArrCheck, checkSize - 1);
	FillArr(nameArrCheckTemp, nameArrCheck, checkSize - 1);
	FillArr(countArrCheckTemp, countArrCheck, checkSize - 1);
	FillArr(priceArrCheckTemp, priceArrCheck, checkSize - 1);
	FillArr(totalPriceArrCheckTemp, totalPriceArrCheck, checkSize - 1);

	std::swap(idArrCheckTemp, idArrCheck);
	std::swap(nameArrCheckTemp, nameArrCheck);
	std::swap(countArrCheckTemp, countArrCheck);
	std::swap(priceArrCheckTemp, priceArrCheck);
	std::swap(totalPriceArrCheckTemp, totalPriceArrCheck);

	delete[]idArrCheckTemp;
	delete[]nameArrCheckTemp;
	delete[]countArrCheckTemp;
	delete[]priceArrCheckTemp;
	delete[]totalPriceArrCheckTemp;
}

void PrintCheck(double& totalSum) {
	std::cout << "№\t" << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Цена за ед\t" << "Кол-во\t" << "Итого\n";

	for (size_t i = 0; i < checkSize; i++)
	{
		std::cout << i + 1 << "\t" << idArrCheck[i] << "\t" << std::left << std::setw(25) << nameArrCheck[i] << "\t" << priceArrCheck[i] << "\t\t" << countArrCheck[i] << totalPriceArrCheck[i] << "\n";
	}
	std::cout << "\nИтого к оплате -> " << totalSum << "\n\n";
}

void StorageReturner() {
	for (size_t i = 0; i < checkSize; i++)
	{
		countArr[idArrCheck[i] - 1] += countArrCheck[i];
	}

	delete[]idArrCheck;
	delete[]nameArrCheck;
	delete[]countArrCheck;
	delete[]priceArrCheck;
	delete[]totalPriceArrCheck;

	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;

	checkSize = 0;
}

bool Login() {
	std::string login, pass;

	while (true)
	{
		std::cout << "Введите логин -> ";
		Getline(login);
		std::cout << "Введите пароль -> ";
		Getline(pass);

		if (login == "exit" && pass == "exit")
		{
			currentStatus = "";
			return false;
		}

		for (size_t i = 0; i < userSize; i++)
		{
			if (login == loginArr[i] && pass == passArr[i])
			{
				system("cls");
				std::cout << "Добро пожаловать, " << loginArr[i] << "\n\n";
				std::cout << "Ваш статус: " << statusArr[i] << "\n\n";
				currentStatus = statusArr[i];
				currentID = userIdArr[i];
				return true;
			}
		}
		Err();
	}
}

void ChangeUserAccounts() {
	std::string choose;
	if (isSetCreated == false)
	{
		SetSpesialSymbols();
	}
	if (isPassSetCreated == false)
	{
		SetPassSymbols();
	}

	while (true)
	{
		system("cls");
		std::cout << "1 - Добавить нового сотрудника\n";
		std::cout << "2 - Показать список персонала\n";
		std::cout << "3 - Изменить пароль сотрудника\n";
		std::cout << "4 - Удаление учетной записи\n";
		std::cout << "0 - Выход из управления персоналом\n";
		std::cout << "Выбор -> ";
		Getline(choose);
		if (choose == "1")
		{
			AddNewUser();
		}
		else if (choose == "2" && userSize > 1)
		{
			ShowUsers();
		}
		else if (choose == "3" && userSize > 1)
		{
			ChangePass();
		}
		else if (choose == "4" && userSize > 1)
		{
			DeleteUser();
		}
		else if (choose == "0")
		{
			if (userSize < 1)
			{
				std::cout << "Нет доступных пользователей\n";
			}
			system("cls");
			break;
		}
		else
		{
			Err();
		}
	}
}

void ShowUsers(int mode) {
	if (mode == 0)
	{
		system("cls");
		std::cout << "№\t" << std::left << std::setw(12) << "Логин\t\t" << "Пароль\t\t\t" << "Должность\n";

		for (size_t i = 1; i < userSize; i++)
		{
			std::cout << i << "\t" << std::left << std::setw(8) << loginArr[i] << "\t\t" << passArr[i] << "\t\t\t" << statusArr[i] << "\n";
		}
		system("pause");
	}
	else if (mode == 1)
	{
		system("cls");
		std::cout << "№\t" << std::left << std::setw(12) << "Логин\t\t" << "Пароль\t\t\t" << "Должность\n";

		for (size_t i = 0; i < userSize; i++)
		{
			std::cout << i << "\t" << std::left << std::setw(8) << loginArr[i] << "\t\t" << passArr[i] << "\t\t\t" << statusArr[i] << "\n";
		}
		Sleep(2000);
	}
}

void AddNewUser() {
	std::string newLogin, newPass, newRole, choose;
	bool exit = true;

	while (exit)
	{
		while (true)
		{
			system("cls");
			std::cout << "Введите логин нового сотрудника или \"exit\" для выхода -> ";
			Getline(newLogin);
			if (newLogin == "exit")
			{
				std::cout << "Отмена добавления нового сотрудника!\n";
				Sleep(1500);
				exit = false;
				break;
			}
			if (CheckLogin(newLogin))
			{
				break;
			}
			else
			{
				std::cout << "Допустимые символы: a-z, A-Z, 0-9\n\n";
				Sleep(1500);
			}
		}

		while (exit)
		{
			system("cls");
			std::cout << "Введите пароль нового сотрудника или \"exit\" для выхода -> ";
			Getline(newPass);
			if (newPass == "exit")
			{
				std::cout << "Отмена добавления нового сотрудника!\n";
				Sleep(1500);
				exit = false;
				break;
			}
			if (CheckPass(newPass))
			{
				break;
			}
			else
			{
				std::cout << "Допустимые символы: a-z, A-Z, 0-9 + символы\n\n";
				Sleep(1500);
			}
		}

		while (exit)
		{
			system("cls");
			std::cout << "Выберите должность для нового сотрудника или \"exit\" для выхода:\n";
			std::cout << "1 - Администратор\n2 - Консультант\nВыбор -> ";
			Getline(choose);
			if (choose == "exit")
			{
				std::cout << "Отмена добавления нового сотрудника!\n";
				Sleep(1500);
				exit = false;
				break;
			}
			if (choose == "1")
			{
				newRole = userStatus[1];
				break;
			}
			else if (choose == "2")
			{
				newRole = userStatus[2];
				break;
			}
			else
			{
				Err();
			}

		}

		while (exit)
		{
			system("cls");
			std::cout << "Сотрудник -> " << newLogin << "\n";
			std::cout << "Пароль -> " << newPass << "\n";
			std::cout << "Должность -> " << newRole << "\n";

			std::cout << "Подтвердить добавление?\n1 - Да\t2 - Нет\nВыбор -> ";
			Getline(choose);
			if (choose == "1")
			{
				userSize++;
				if (newRole == userStatus[2])
				{
					staffCount++;
				}
				std::string* loginArrTemp = new std::string[userSize];
				std::string* passArrTemp = new std::string[userSize];
				std::string* statusArrTemp = new std::string[userSize];
				double* salseArrTemp = new double[userSize];
				unsigned int* userIDTemp = new unsigned int[userSize];

				FillArr(loginArrTemp, loginArr, userSize - 1);
				FillArr(passArrTemp, passArr, userSize - 1);
				FillArr(statusArrTemp, statusArr, userSize - 1);
				FillArr(salseArrTemp, salseArr, userSize - 1);
				FillArr(userIDTemp, userIdArr, userSize - 1);

				loginArrTemp[userSize - 1] = newLogin;
				passArrTemp[userSize - 1] = newPass;
				statusArrTemp[userSize - 1] = newRole;
				salseArrTemp[userSize - 1] = 0.0;
				userIDTemp[userSize - 1] = userSize;

				std::swap(loginArrTemp, loginArr);
				std::swap(passArrTemp, passArr);
				std::swap(statusArrTemp, statusArr);
				std::swap(salseArrTemp, salseArr);
				std::swap(userIDTemp, userIdArr);

				delete[]loginArrTemp, passArrTemp, statusArrTemp, salseArrTemp, userIDTemp;
				std::cout << "Идет обработка...";
				Sleep(1500);
				std::cout << "Сотрудник успешно добавлен!";
				exit = false;
				Sleep(1500);
				break;
			}
			else if (choose == "2")
			{
				std::cout << "Отмена\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void ChangePass() {
	std::string newPass1, newPass2, choose;
	int userNumber = 0;
	int isAdmin = 0;

	while (true)
	{
		if (currentStatus == userStatus[0])
		{
			ShowUsers(1);
			isAdmin = 0;
		}
		else
		{
			ShowUsers();
			isAdmin = 1;
		}
		system("cls"); std::cout << "Выберите номер сотрудника или \"exit\" для выхода -> ";
		Getline(choose);
		if (choose == "exit")
		{
			std::cout << "Отмена изменения пароля!\n";
			Sleep(1500);
			break;
		}
		else if (IsNumber(choose))
		{
			userNumber = std::stoi(choose);
			if (userNumber < isAdmin || userNumber > userSize - 1)
			{
				std::cout << "Сотрудника с таким номером не существует!\n";
				Sleep(1500);
				break;
			}

			if (currentStatus == userStatus[1] && statusArr[userNumber] == userStatus[1])
			{
				std::cout << "Нельзя менять пароль администраторам\n";
				Sleep(1500);
				break;
			}

			for (size_t i = isAdmin; i < userSize; i++)
			{
				if (i == userNumber)
				{
					system("cls");
					std::cout << "Введите новый пароль для сотрудника -> " << loginArr[i] << " -> ";
					Getline(newPass1);
					std::cout << "Подтвердите пароль для сотрудника " << loginArr[i] << " -> ";
					Getline(newPass2);
					if (CheckPass(newPass1) && CheckPass(newPass2) && newPass1 == newPass2)
					{
						passArr[i] = newPass1;
						std::cout << "Пароль успешно изменен!\n";
						Sleep(1500);
						break;
					}
					else
					{
						std::cout << "Повторите попытку\n";
						Sleep(1500);
						i--;
					}
				}
			}
		}
		else
		{
			Err();
		}
	}
}

void DeleteUser() {
	std::string chooseId, choose, checkPass;
	int userNumber = 0;
	int isAdmin = 0;

	while (true)
	{
		if (currentStatus == userStatus[0])
		{
			if (userSize < 2)
			{
				std::cout << "Нет доступных сотрудников для удаления\n";
				Sleep(1500);
				break;
			}
			ShowUsers();
			isAdmin = 1;
		}
		else if (currentStatus == userStatus[1])
		{
			if (staffCount < 1)
			{
				std::cout << "Нет доступных сотрудников для удаления\n";
				Sleep(1500);
				break;
			}
		}
		ShowUsers();
		isAdmin = 1;
		std::cout << "Введите номер сотрудника для удаления -> ";
		Getline(choose);
		if (choose == "exit")
		{
			std::cout << "Отмена удаления сотрудника!\n";
			Sleep(1500);
			break;
		}
		else if (IsNumber(choose))
		{
			userNumber = std::stoi(choose);
			if (userNumber < isAdmin || userNumber > userSize - 1)
			{
				std::cout << "Сотрудника с таким номером не существует!\n";
				Sleep(1500);
			}
			for (size_t i = isAdmin; i < userSize; i++)
			{
				if (i == userNumber)
				{
					system("cls");

					if (currentStatus == userStatus[1] && statusArr[userNumber] != userStatus[2])
					{
						std::cout << "Нельзя удалять администраторов\n";
						Sleep(1500);
						break;
					}

					std::cout << "Удаление сотрудника -> " << loginArr[i] << "\n\n";
					std::cout << "Для подтверждения введите пароль старшего администратора или \"exit\" для выхода ->";
					Getline(checkPass);
					if (checkPass == "exit")
					{
						std::cout << "Отмена удаления сотрудника -> " << loginArr[i] << "\n\n";
						Sleep(1500);
						break;
					}
					else if (checkPass == passArr[0])
					{
						userSize--;
						if (statusArr[userNumber] == userStatus[2])
						{
							staffCount--;
						}
						std::string* loginArrTemp = new std::string[userSize];
						std::string* passArrTemp = new std::string[userSize];
						std::string* statusArrTemp = new std::string[userSize];
						double* salseArrTemp = new double[userSize];
						unsigned int* userIDTemp = new unsigned int[userSize];

						for (size_t i = 0, c = 0; i < userSize; i++, c++)
						{
							if (userNumber == c)
							{
								c++;
							}
							loginArrTemp[i] = loginArr[c];
							passArrTemp[i] = passArr[c];
							statusArrTemp[i] = statusArr[c];
							salseArrTemp[i] = salseArr[c];
							userIDTemp[i] = userIdArr[c];
						}

						std::swap(loginArrTemp, loginArr);
						std::swap(passArrTemp, passArr);
						std::swap(statusArrTemp, statusArr);
						std::swap(salseArrTemp, salseArr);
						std::swap(userIDTemp, userIdArr);

						delete[]loginArrTemp, passArrTemp, statusArrTemp, salseArrTemp, userIDTemp;
						std::cout << "Идет обработка...";
						Sleep(1500);
						std::cout << "Сотрудник успешно удален!";
						Sleep(1500);
						break;
					}
					else
					{
						std::cout << "Неверный пароль\n";
						Sleep(1500);
						i--;
					}
				}
			}
		}
		else
		{
			Err();
		}
	}
}
void CreateStorage() {
	const size_t staticSize = 10;

	unsigned int id[staticSize]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	std::string name[staticSize]
	{
		"Зубная паста Colgate",
		"Электрическая щетка Oral-B",
		"Зубная нить Dentek",
		"Ополаскиватель Listerine",
		"Отбеливающий гель",
		"Ирригатор Waterpik",
		"Зубные ёршики",
		"Скребок для языка",
		"Каппы для отбеливания",
		"Дентальные салфетки"
	};
	double price[staticSize]
	{
		450, 3450, 280, 620, 890, 5200, 340, 190, 1200, 310
	};
	unsigned int count[staticSize]{ 23, 14, 35, 28, 16, 8, 42, 25, 12, 30 };

	if (isStorageCreate)
	{
		delete[]idArr, nameArr, countArr, priceArr;
	}

	storageSize = staticSize;
	idArr = new unsigned int[storageSize];
	nameArr = new std::string[storageSize];
	countArr = new unsigned int[storageSize];
	priceArr = new double[storageSize];
	isStorageCreate = true;

	FillArr(idArr, id, storageSize);
	FillArr(nameArr, name, storageSize);
	FillArr(countArr, count, storageSize);
	FillArr(priceArr, price, storageSize);

}
void CreateNewStorage() {
	system("cls");

	std::string choose;

	while (true)
	{
		std::cout << "1 - Начать продажу товаров\n";
		std::cout << "2 - Показать ассортимент\n";
		std::cout << "3 - Пополнить запасы\n";
		std::cout << "4 - Списать товар\n";
		std::cout << "5 - Изменить цену\n";
		std::cout << "6 - Управление ассортиментом\n";
		std::cout << "7 - Управление персоналом\n";
		std::cout << "8 - Финансовый отчет\n";
		std::cout << "0 - Завершить смену\n";
		std::cout << "Выбор -> ";
		Getline(choose);

		if (choose == "1")
		{

		}
		else if (choose == "2" && storageSize > 0)
		{

			ShowStorage();
		}
		else if (choose == "3" && storageSize > 0)
		{
			AddStorageItem();
		}
		else if (choose == "4" && storageSize > 0)
		{
			RemoveStorageItem();
		}
		else if (choose == "5" && storageSize > 0)
		{
			ChengePrice();
		}
		else if (choose == "6")
		{
			ChangeStorage();
		}
		else if (choose == "7")
		{
			ChangeUserAccounts();
		}
		else if (choose == "8")
		{

		}
		else if (choose == "0")
		{

		}
		else
		{
			if (storageSize <= 0)
			{
				std::cout << "Отсутствуют товары для редактирования!\n";
			}
			Err();
		}
	}
}
void ShowStorage(int mode) {
	if (mode == 0)
	{
		system("cls");
		std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Цена\t" << "Кол-во\n";

		for (size_t i = 0; i < storageSize; i++)
		{
			std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\t" << priceArr[i] << "\t" << countArr[i] << "\n";
		}
		system("pause");
		system("cls");
	}
	else if (mode == 1)
	{
		std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Кол-во\n";

		for (size_t i = 0; i < storageSize; i++)
		{
			std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\t" << countArr[i] << "\n";
		}
	}
	else if (mode == 2)
	{
		std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Цена\n.";

		for (size_t i = 0; i < storageSize; i++)
		{
			std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\t" << priceArr[i] << "\n";
		}
	}

	else if (mode == 3)
	{
		std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\n";

		for (size_t i = 0; i < storageSize; i++)
		{
			std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\n";
		}
	}
}

void AddStorageItem() {
	std::string chooseId, chooseCount, choose;
	unsigned int id = 0, count = 0;

	while (true)
	{
		system("cls");
		ShowStorage(1);
		std::cout << "Введите ID товара или \"exit\" для выхода -> ";
		Getline(chooseId);

		if (chooseId == "exit")
		{
			std::cout << "Отмена операции пополнения запасов!\n";
			Sleep(1500);
			system("cls");
			break;
		}

		std::cout << "Введите количество товара для пополнения -> ";
		Getline(chooseCount);


		if (IsNumber(chooseId) && IsNumber(chooseCount))
		{
			id = std::stoi(chooseId) - 1;
			count = std::stoi(chooseCount);

			if (id < 0 || id > storageSize - 1 || count < 0 || count > maxItemSize)
			{
				std::cout << "Неверный ID или количество\nМаксимальное количество - " << maxItemSize;
				Sleep(1500);
			}
			else
			{
				std::cout << std::left << std::setw(25) << nameArr[id] << "\t" << countArr[id] << " -----> " << countArr[id] + count << "\n\n";
				std::cout << "Подтвердить операцию?\n Да - 1\t Нет - 2\nВыбор -> ";
				Getline(choose);
				if (choose == "1")
				{
					countArr[id] += count;
					std::cout << "Запасы успешно пополнены!\n\n";
					Sleep(1500);
					system("cls");
					break;
				}
				else if (choose == "2")
				{
					std::cout << "Отмена операции!\n";
					Sleep(1500);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void RemoveStorageItem() {
	std::string chooseId, chooseCount, choose;
	unsigned int id = 0, count = 0;

	while (true)
	{
		system("cls");
		ShowStorage(1);
		std::cout << "Введите ID товара или \"exit\" для выхода -> ";
		Getline(chooseId);

		if (chooseId == "exit")
		{
			std::cout << "Отмена операции списания товара!\n";
			Sleep(1500);
			system("cls");
			break;
		}

		std::cout << "Введите количество товара для списания -> ";
		Getline(chooseCount);


		if (IsNumber(chooseId) && IsNumber(chooseCount))
		{
			id = std::stoi(chooseId) - 1;
			count = std::stoi(chooseCount);

			if (id < 0 || id > storageSize - 1 || count < 0 || count > countArr[id])
			{
				std::cout << "Неверный ID или количество\nМаксимальное количество - " << maxItemSize;
				Sleep(1500);
			}
			else
			{
				std::cout << std::left << std::setw(25) << nameArr[id] << "\t" << countArr[id] << " -----> " << countArr[id] - count << "\n\n";
				std::cout << "Подтвердить операцию?\n Да - 1\t Нет - 2\nВыбор -> ";
				Getline(choose);
				if (choose == "1")
				{
					countArr[id] -= count;
					std::cout << "Товар успешно списан!\n\n";
					Sleep(1500);
					system("cls");
					break;
				}
				else if (choose == "2")
				{
					std::cout << "Отмена операции!\n";
					Sleep(1500);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void ChengePrice() {
	std::string chooseId, choosePrice, choose;
	unsigned int id = 0;
	double newPrice;

	while (true)
	{
		system("cls");
		ShowStorage(2);
		std::cout << "Введите ID товара или \"exit\" для выхода -> ";
		Getline(chooseId);

		if (chooseId == "exit")
		{
			std::cout << "Отмена изменения цены!\n";
			Sleep(1500);
			system("cls");
			break;
		}

		std::cout << "Введите новую цену для товара -> ";
		Getline(choosePrice);


		if (IsNumber(chooseId) && IsNumber(choosePrice))
		{
			id = std::stoi(chooseId) - 1;
			newPrice = std::stod(choosePrice);

			if (id < 0 || id > storageSize - 1 || newPrice < 0 || newPrice > 499999)
			{
				std::cout << "Неверный ID или цена\nМаксимальная цена - " << 499999;
				Sleep(1500);
			}
			else
			{
				std::cout << std::left << std::setw(25) << nameArr[id] << "\t" << priceArr[id] << " -----> " << countArr[id] - newPrice << "\n\n";
				std::cout << "Подтвердить изменение?\n Да - 1\t Нет - 2\nВыбор -> ";
				Getline(choose);
				if (choose == "1")
				{
					priceArr[id] = newPrice;
					std::cout << "Цена успешно обновлена!\n\n";
					Sleep(1500);
					system("cls");
					break;
				}
				else if (choose == "2")
				{
					std::cout << "Отмена операции!\n";
					Sleep(1500);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void ChangeStorage() {
	std::string choose;
	while (true)
	{
		system("cls");
		std::cout << "1 - Добавить новый товар\n";
		std::cout << "2 - Изменить название товара\n";
		std::cout << "3 - Удалить товар из ассортимента\n";
		std::cout << "0 - Выход из управления ассортиментом\n";
		std::cout << "Выбор -> ";
		Getline(choose);
		if (choose == "1")
		{
			AddNewItem();
		}
		else if (choose == "2" && storageSize > 0)
		{
			ChengeName();
		}
		else if (choose == "3" && storageSize > 0)
		{
			DeleteItem();
		}
		else if (choose == "0")
		{
			system("cls");
			break;
		}
		else
		{
			Err();
		}
	}
}

void AddNewItem() {
	std::string newName, newPrice, newCount, choose;
	double price = 0.0, count = 0.0;
	bool exit = true;


	while (true)
	{
		while (true)
		{
			system("cls");

			std::cout << "\tДобавление нового товара в ассортимент!\n\nВведите \"exit\" для отмены операции\n\n";

			std::cout << "Введите название нового товара -> ";

			Getline(newName);

			if (newName == "exit")
			{
				std::cout << "Операция добавления товара отменена!\n\n";
				Sleep(1500);
				exit = false;
				break;
			}

			if (newName.size() <= 0 || newName.size() >= 60)
			{
				std::cout << "Ошибка: Максимальная длина названия 60 символов\n";
				Sleep(1500);
				system("cls");
			}
			else
			{
				break;
			}
		}

		while (exit)
		{
			std::cout << "Введите количество нового товара -> ";
			Getline(newCount);

			if (newCount == "exit")
			{
				std::cout << "Операция добавления товара отменена!\n\n";
				Sleep(1500);
				exit = false;
				break;
			}

			if (IsNumber(newCount))
			{
				count = std::stoi(newCount);
				if (count > maxItemSize)
				{
					std::cout << "Ошибка максимального количества товара! Не более " << maxItemSize << " ед.\n\n";
				}
				else
				{
					break;
				}
			}
		}

		while (exit)
		{
			std::cout << "Введите цену нового товара -> ";
			Getline(newPrice);

			if (newPrice == "exit")
			{
				std::cout << "Операция добавления товара отменена!\n\n";
				Sleep(1500);
				exit = false;
				break;
			}

			if (IsNumber(newPrice))
			{
				price = std::stoi(newPrice);
				if (price > 499999)
				{
					std::cout << "Ошибка максимальной цены товара! Не более " << 499999 << " руб.\n\n";
					Sleep(1500);
				}
				else
				{
					break;
				}
			}

		}

		system("cls");

		if (exit)
		{
			std::cout << "Новый товар: " << newName << "\nКоличество: " << newCount << "\nЦена: " << price << "\n\n";
			std::cout << "Подтвердить добавление?\n1 - Да\t2 - Нет\nВыбор -> ";
			Getline(choose);

			if (choose == "1")
			{
				storageSize++;
				unsigned int* idArrTemp = new unsigned int[storageSize];
				std::string* nameArrTemp = new std::string[storageSize];
				unsigned int* countArrTemp = new unsigned int[storageSize];
				double* priceArrTemp = new double[storageSize];

				FillArr(idArrTemp, idArr, storageSize - 1);
				FillArr(nameArrTemp, nameArr, storageSize - 1);
				FillArr(countArrTemp, countArr, storageSize - 1);
				FillArr(priceArrTemp, priceArr, storageSize - 1);

				idArrTemp[storageSize - 1] = storageSize;
				nameArrTemp[storageSize - 1] = newName;
				priceArrTemp[storageSize - 1] = price;
				countArrTemp[storageSize - 1] = count;

				std::swap(idArr, idArrTemp);
				std::swap(nameArr, nameArrTemp);
				std::swap(countArr, countArrTemp);
				std::swap(priceArr, priceArrTemp);

				delete[]idArrTemp, nameArrTemp, priceArrTemp, countArrTemp;
				std::cout << "Идет обработка...";
				Sleep(2000);
				std::cout << "Товар успешно добавлен в ассортимент!\n\n";
				Sleep(1500);
			}
			else if (choose == "2")
			{
				std::cout << "Операция отменена\n\n";
				Sleep(1500);
			}
			else
			{
				Err();
			}
		}

		if (!exit == false)
		{
			break;
		}
	}
}

void ChengeName() {
	std::string newName, choose, chooseId;
	unsigned int id = 0;

	while (true)
	{
		system("cls");
		ShowStorage(3);
		std::cout << "Введите ID товара или \"exit\" для выхода -> ";
		Getline(chooseId);

		if (chooseId == "exit")
		{
			std::cout << "Операция изменения названия отменена!\n\n";
			Sleep(1500);
			break;
		}

		std::cout << "Введите новое название товара -> ";
		Getline(newName);

		if (newName.size() <= 0 || newName.size() >= 60 || newName == "exit")
		{
			std::cout << "Ошибка: Максимальная длина названия 60 символов\n";
			Sleep(1500);
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;

			if (id < 0 || id > storageSize - 1)
			{
				std::cout << "Ошибка ID\n";
				Sleep(1500);
			}
			else
			{
				std::cout << std::left << std::setw(25) << nameArr[id] << "\t" << newName[id] << " -----> " << newName << "\n\n";
				std::cout << "Подтвердить изменение?\n Да - 1\t Нет - 2\nВыбор -> ";
				Getline(choose);
				if (choose == "1")
				{
					nameArr[id] = newName;
					std::cout << "Название товара успешно изменено\n";
					Sleep(1500);
					break;
				}
				else if (choose == "2")
				{
					std::cout << "Операция отменена\n";
					Sleep(1500);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void DeleteItem() {
	std::string chooseId, choose;
	unsigned int id = 0;

	while (true)
	{
		system("cls");
		ShowStorage(3);
		std::cout << "\nВведите ID товара для удаления или \"exit\" для выхода";
		Getline(chooseId);
		if (chooseId == "exit")
		{
			std::cout << "Операция удаления товара отменена!\n\n";
			Sleep(1500);
			break;
		}

		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > storageSize - 1)
			{
				std::cout << "Ошибка ID\n";
				Sleep(1500);
			}
			else
			{
				std::cout << "Удаляемый товар -> " << nameArr[id] << "\n\n";
				std::cout << "Подтвердить удаление?\n1 - Да\t2 - Нет\nВыбор -> ";
				Getline(choose);

				if (choose == "1")
				{
					storageSize--;
					unsigned int* idArrTemp = new unsigned int[storageSize];
					std::string* nameArrTemp = new std::string[storageSize];
					unsigned int* countArrTemp = new unsigned int[storageSize];
					double* priceArrTemp = new double[storageSize];

					for (size_t i = 0, c = 0; i < storageSize; i++, c++)
					{
						if (id == c)
						{
							c++;
						}
						idArrTemp[i] = i + 1;
						nameArrTemp[i] = nameArr[c];
						countArrTemp[i] = countArr[c];
						priceArrTemp[i] = priceArr[c];
					}

					std::swap(idArr, idArrTemp);
					std::swap(nameArr, nameArrTemp);
					std::swap(countArr, countArrTemp);
					std::swap(priceArr, priceArrTemp);

					delete[]idArrTemp, nameArrTemp, priceArrTemp, countArrTemp;
					std::cout << "Идет обработка...";
					Sleep(2000);
					std::cout << "Товар успешно удален из ассортимента!\n\n";
					Sleep(1500);
					break;
				}
				else if (choose == "2")
				{
					std::cout << "Операция удаления отменена!\n";
					Sleep(1500);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void SwohSuperAgminMenu() {
	system("cls");

	std::string choose;

	while (true)
	{
		std::cout << "1 - Начать продажу товаров\n";
		std::cout << "2 - Показать ассортимент\n";
		std::cout << "3 - Пополнить запасы\n";
		std::cout << "4 - Списать товар\n";
		std::cout << "5 - Изменить цену\n";
		std::cout << "6 - Управление ассортиментом\n";
		std::cout << "7 - Управление персоналом\n";
		std::cout << "8 - Финансовый отчет\n";
		std::cout << "0 - Завершить рабочую смену\n";
		std::cout << "Выбор -> ";
		Getline(choose);

		if (choose == "1" && storageSize > 0)
		{
			Selling();
		}
		else if (choose == "2" && storageSize > 0)
		{
			ShowStorage();
		}
		else if (choose == "3" && storageSize > 0)
		{
			AddStorageItem();
		}
		else if (choose == "4" && storageSize > 0)
		{
			RemoveStorageItem();
		}
		else if (choose == "5" && storageSize > 0)
		{
			ChengePrice();
		}
		else if (choose == "6")
		{
			ChangeStorage();
		}
		else if (choose == "7")
		{
			ChangeUserAccounts();
		}
		else if (choose == "8")
		{
			ShowIncome();
		}
		else if (choose == "0")
		{
			if (Logout() == true)
			{
				break;
			}
			system("cls");
		}
		else
		{
			Err();
		}
	}
}