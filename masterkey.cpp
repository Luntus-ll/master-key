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

void generatePassword() {
    cout << "\nГенератор паролей\n";
    int length;
    cout << "Длина пароля (6-20): ";
    cin >> length;

    if (length < 6) length = 6;
    if (length > 20) length = 20;

    string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%";
    string password;

    for (int i = 0; i < length; i++) {
        password += chars[rand() % chars.length()];
    }

    cout << "Ваш пароль: " << password << endl;
}

int main() {
    setlocale(LC_ALL, "RUS");
    srand(time(0));
    loadFromFile();

    int choice;

    do {
        cout << "\nМенеджер паролей\n";
        cout << "1. Добавить аккаунт\n";
        cout << "2. Список аккаунтов\n";
        cout << "3. Поиск\n";
        cout << "4. Удалить аккаунт\n";
        cout << "5. Сгенерировать пароль\n";
        cout << "6. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: addAccount(); break;
        case 2: viewAccounts(); break;
        case 3: searchAccount(); break;
        case 4: deleteAccount(); break;
        case 5: generatePassword(); break;
        case 6: cout << "До свидания\n"; break;
        default: cout << "Неверный выбор\n";
        }

        if (choice != 6) {
            cout << "\nНажмите Enter";
            cin.ignore();
            cin.get();
        }

    } while (choice != 6);

    return 0;
}
