#include "../HeaderFiles/ClientManager.h"

CLientManager::CLientManager(std::string connect) : usingBD(connect){}

void CLientManager::initDbStructure() {
	std::string nameTable;
	bool flag = false;
	std::cout << "Введите имя новой таблицы: ";
	std::cin >> nameTable;
	for (int i = 0; i < vecTables.size(); i++) {
		if (nameTable == vecTables[i].second) { flag = true; break;}
	}
	if (flag == false) {
		vecTables.push_back(std::make_pair(vecTables.size() + 1, nameTable));
		pqxx::work bd{ usingBD };
		bd.exec("CREATE TABLE IF NOT EXISTS " + vecTables[vecTables.size()-1].second + "(idUsers SERIAL PRIMARY KEY, firstNameUser VARCHAR(60), lastNameUser VARCHAR(60), emailUser VARCHAR(60) UNIQUE);");
		bd.commit();
		std::cout << "Таблица с именем " + vecTables[vecTables.size() - 1].second + "создана. \n";
	}
	else {
		std::cout << "Таблица с таким именем уже существует в нашей БД. \n";
	}
}

void CLientManager::addClient(const std::string& firstName, const std::string& lastName, const std::string& email) {

	pqxx::work bd{ usingBD };
	bd.exec("INSERT INTO " + nameActiveTable + " (firstNameUser, lastNameUser, emailUser) VALUES('" + bd.esc(firstName) + "', '" + bd.esc(lastName) + "', '" + bd.esc(email) + "');");
	bd.commit();
	std::cout << "Клиент добавлен" << std::endl;
}

void CLientManager::showAllAvailableTables() {
	for (std::pair p : vecTables) {
		std::cout << p.first + " " + p.second << std::endl;
	}
}

//void CLientManager::changingActiveTable() {
//	showAllAvailableTables();
//	std::cout << "Выберите активную таблицу: ";
//
//
//}