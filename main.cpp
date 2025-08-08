#include <iostream>
#include <locale.h>

#include "HeaderFiles/ClientManager.h"

void PossibleActions() {
    std::cout << "1. Создать таблицу.\n";
    std::cout << "2. Добавить клиента. \n";
    std::cout << "3. Показать все доступные таблицы. \n";
    std::cout << "0. Выйти из программы.\n\n";
}

void СhoiceManager( CLientManager& clm) {
    int choiceNum;
    do {
        PossibleActions();
        std::cout << "Введите выбранное вами действие: ";
        std::cin >> choiceNum;
        std::string name, lastName, email;
        switch (choiceNum) {
            case 1:
                clm.initDbStructure();
                std::cout << std::endl;
                break;
            case 2:
                std::cout << "Введите имя клиента: ";
                std::cin >> name;
                std::cout << "Введите фамилию клиента: ";
                std::cin >> lastName;
                std::cout << "Введите email клиента: ";
                std::cin >> email;
                clm.addClient(name, lastName, email);
                std::cout << std::endl;
                break;
            case 3:
                std::cout << std::endl;
                clm.showAllAvailableTables();
                std::cout << std::endl;
                break;
            case 0:
                exit(0);
        }
    } while (choiceNum != 0);
}

int main() {
	setlocale(LC_ALL, "Rus");
    std::string connection(
        "host=localhost "
        "port=5432 "
        "dbname=Homework_5.1 "
        "user=postgres "
        "password=sssel123154 ");
	try {
        
        CLientManager cm(connection);
        std::cout << "Connection OK" << std::endl;
        while (true) {
            СhoiceManager(cm);
        }
	}
    catch (pqxx::sql_error e) {
        std::cout << e.what() << std::endl;
    }
    catch (std::exception e) {
        std::cout << e.what() << std::endl;
    }
    system("pause");
    return 0;
}