#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

struct Account {
    string service;
    string login;
    string password;
};

vector<Account> accounts;
string filename = "passwords.txt";

void saveToFile() {
    ofstream file(filename);
    for (const auto& acc : accounts) {
        file << acc.service << endl;
        file << acc.login << endl;
        file << acc.password << endl;
    }
    file.close();
}

void loadFromFile() {
    accounts.clear();
    ifstream file(filename);
    if (!file) return;

    Account acc;
    while (getline(file, acc.service)) {
        getline(file, acc.login);
        getline(file, acc.password);
        accounts.push_back(acc);
    }
    file.close();
}

void addAccount() {
    Account newAcc;
    cout << "\nДобавление аккаунта\n";
    cout << "Сервис: ";
    cin.ignore();
    getline(cin, newAcc.service);
    cout << "Логин: ";
    getline(cin, newAcc.login);
    cout << "Пароль: ";
    getline(cin, newAcc.password);

    accounts.push_back(newAcc);
    saveToFile();
    cout << "Аккаунт добавлен\n";
}

void viewAccounts() {
    if (accounts.empty()) {
        cout << "\nНет сохранённых аккаунтов.\n";
        return;
    }

    cout << "\nСписок аккаунтов\n";
    for (size_t i = 0; i < accounts.size(); i++) {
        cout << i + 1 << ". " << accounts[i].service
            << " (" << accounts[i].login << ")\n";
    }

    cout << "\nВведите номер для просмотра (0 для выхода): ";
    int choice;
    cin >> choice;

    if (choice > 0 && choice <= accounts.size()) {
        Account& acc = accounts[choice - 1];
        cout << "\n Подробно\n";
        cout << "Сервис: " << acc.service << endl;
        cout << "Логин: " << acc.login << endl;
        cout << "Пароль: " << acc.password << endl;
    }
}

void searchAccount() {
    if (accounts.empty()) {
        cout << "\nНет аккаунтов.\n";
        return;
    }

    cout << "\nПоиск: ";
    string query;
    cin.ignore();
    getline(cin, query);
    
    //Запрос к нижнему регистру
    transform(query.begin(), query.end(), query.begin(), ::tolower);

    bool found = false;
    for (const auto& acc : accounts) {
        string serviceLower = acc.service;
        transform(serviceLower.begin(), serviceLower.end(), serviceLower.begin(), ::tolower);

        if (serviceLower.find(query) != string::npos) {
            cout << "\nНайдено: " << acc.service << endl;
            cout << "Логин: " << acc.login << endl;
            cout << "Пароль: " << acc.password << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Ничего не найдено.\n";
    }
}

void deleteAccount() {
    if (accounts.empty()) {
        cout << "\nНет аккаунтов для удаления.\n";
        return;
    }

    viewAccounts();
    cout << "Введите номер для удаления (0 для отмены): ";
    int choice;
    cin >> choice;

    if (choice > 0 && choice <= accounts.size()) {
        cout << "Удалить " << accounts[choice - 1].service << "? (y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            accounts.erase(accounts.begin() + choice - 1);
            saveToFile();
            cout << "Аккаунт удален\n";
        }
    }
}
