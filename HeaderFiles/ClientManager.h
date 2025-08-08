#pragma once
#include <pqxx\pqxx>
#include <iostream>
#include <vector>

class CLientManager {
private:
	pqxx::connection usingBD;
    std::string nameActiveTable;
    /*void changingActiveTable();*/
    std::vector<std::pair<int, std::string>> vecTables;
public:
	CLientManager(std::string connect);
    void initDbStructure();
    void addClient(const std::string& firstName, const std::string& lastName, const std::string& email);
    void showAllAvailableTables();
    /*void addPhoneNumber(int clientId, const std::string& phoneNumber);*/
    /*void updateClient(int clientId, const std::string& firstName, const std::string& lastName, const std::string& email);
    void removeClient(int clientId);
    int findClient(const std::string& email);*/
};