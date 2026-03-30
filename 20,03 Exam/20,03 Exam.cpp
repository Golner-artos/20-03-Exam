//Первое задание
//Реализовать простейший файловый менеджер с использованием ООП
//(классы, наследование и так далее).
//Файловый менеджер должен иметь такие возможности :
//показывать содержимое дисков;
//создавать папки / файлы;
//удалять папки / файлы;
//переименовывать папки / файлы;
//копировать / переносить папки / файлы;
//вычислять размер папки / файла;
//производить поиск по маске(с поиском по подпапкам) и так далее.


//#include <iostream>
//#include <filesystem>
//#include <string>
//#include <fstream>
//
//using namespace std;
//namespace fs = std::filesystem;
//
//class FileSystemEntity {
//protected:
//    string path;
//
//public:
//    FileSystemEntity(const string& p) : path(p) {}
//
//    virtual void showInfo() = 0;
//    virtual uintmax_t getSize() = 0;
//};
//
//class FileEntity : public FileSystemEntity {
//public:
//    FileEntity(const string& p) : FileSystemEntity(p) {}
//
//    void showInfo() override {
//        cout << "File: " << path << endl;
//    }
//
//    uintmax_t getSize() override {
//        return fs::file_size(path);
//    }
//};
//
//class FolderEntity : public FileSystemEntity {
//public:
//    FolderEntity(const string& p) : FileSystemEntity(p) {}
//
//    void showInfo() override {
//        cout << "Folder: " << path << endl;
//    }
//
//    uintmax_t getSize() override {
//        uintmax_t size = 0;
//
//        for (auto& entry : fs::recursive_directory_iterator(path)) {
//            if (fs::is_regular_file(entry.path())) {
//                size += fs::file_size(entry.path());
//            }
//        }
//
//        return size;
//    }
//};
//
//class FileManager {
//public:
//    void showContents(const string& disk) {
//        cout << "Contents of: " << disk << endl;
//
//        for (auto& entry : fs::directory_iterator(disk)) {
//            cout << entry.path().string() << endl;
//        }
//    }
//
//    void createFolder(const string& path) {
//        fs::create_directory(path);
//        cout << "Folder created";
//    }
//
//    void createFile(const string& path) {
//        std::ofstream file(path);
//        file.close();
//        cout << "File created";
//    }
//
//    void removeEntity(const string& path) {
//        fs::remove_all(path);
//        cout << "Deleted successfully";
//    }
//
//    void renameEntity(const string& oldName, const string& newName) {
//        fs::rename(oldName, newName);
//        cout << "Renamed successfully";
//    }
//
//    void copyEntity(const string& source, const string& destination) {
//        fs::copy(source, destination, fs::copy_options::recursive);
//        cout << "Copied successfully";
//    }
//
//    void moveEntity(const string& source, const string& destination) {
//        fs::rename(source, destination);
//        cout << "Moved successfully";
//    }
//
//    void searchByMask(const string& folder, const string& mask) {
//        cout << "Search results: ";
//
//        for (auto& entry : fs::recursive_directory_iterator(folder)) {
//            if (entry.path().filename().string().find(mask) != string::npos) {
//                cout << entry.path().string() << endl;
//            }
//        }
//    }
//};
//
//int main() {
//    FileManager fm;
//
//    int choice;
//    string path1, path2;
//
//    do {
//        cout << "1. Show disk contents";
//        cout << "2. Create folder";
//        cout << "3. Create file";
//        cout << "4. Delete file/folder";
//        cout << "5. Rename";
//        cout << "6. Copy";
//        cout << "7. Move";
//        cout << "8. Search by mask";
//        cout << "0. Exit";
//        cout << "Choose: ";
//        cin >> choice;
//        cin.ignore();
//
//        switch (choice) {
//        case 1:
//            getline(cin, path1);
//            fm.showContents(path1);
//            break;
//
//        case 2:
//            getline(cin, path1);
//            fm.createFolder(path1);
//            break;
//
//        case 3:
//            getline(cin, path1);
//            fm.createFile(path1);
//            break;
//
//        case 4:
//            getline(cin, path1);
//            fm.removeEntity(path1);
//            break;
//
//        case 5:
//            getline(cin, path1);
//            getline(cin, path2);
//            fm.renameEntity(path1, path2);
//            break;
//
//        case 6:
//            getline(cin, path1);
//            getline(cin, path2);
//            fm.copyEntity(path1, path2);
//            break;
//
//        case 7:
//            getline(cin, path1);
//            getline(cin, path2);
//            fm.moveEntity(path1, path2);
//            break;
//
//        case 8:
//            getline(cin, path1);
//            getline(cin, path2);
//            fm.searchByMask(path1, path2);
//            break;
//        }
//
//    } while (choice != 0);
//
//    return 0;
//}

//Третье задание
//Создайте систему управления персональными финансами.
//Система должна иметь следующие возможности :
//Наличие разных кошельков и карт(дебитных / кредитных).
//Пополнение кошельков и карт.
//Внесение затрат.Каждая затрата относится к определенной категории.
//Формирование отчётов по затратам и категориям :
//день;
//неделя;
//месяц.
//Формирование рейтингов по максимальным суммам :
//топ - 3 затрат :
//    неделя;
//месяц.
//топ - 3 категорий:
//неделя;
//месяц.
//Сохранение отчётов и рейтингов в файл.


#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class Expense {
public:
    string category;
    double amount;
    string period; 

    Expense(string cat, double amt, string per)
        : category(cat), amount(amt), period(per) {
    }
};

class Wallet {
protected:
    string name;
    double balance;
    vector<Expense> expenses;

public:
    Wallet(string n, double b = 0) : name(n), balance(b) {}

    virtual void deposit(double amount) {
        balance += amount;
        cout << "Added: $" << amount << endl;
    }

    virtual void spend(double amount, string category, string period) {
        if (balance >= amount) {
            balance -= amount;
            expenses.push_back(Expense(category, amount, period));
            cout << "Spent: $" << amount << " [" << category << "]";
        }
        else {
            cout << "Not enough money!\n";
        }
    }

    void showBalance() {
        cout << name << " balance: $" << balance << endl;
    }

    vector<Expense>& getExpenses() {
        return expenses;
    }

    string getName() {
        return name;
    }
};

class DebitCard : public Wallet {
public:
    DebitCard(string n, double b = 0) : Wallet(n, b) {}
};

class CreditCard : public Wallet {
private:
    double creditLimit;

public:
    CreditCard(string n, double limit)
        : Wallet(n, 0), creditLimit(limit) {
    }

    void spend(double amount, string category, string period) override {
        if (balance + creditLimit >= amount) {
            balance -= amount;
            expenses.push_back(Expense(category, amount, period));
            cout << "Spent from credit: $" << amount << endl;
        }
        else {
            cout << "Credit limit exceeded!\n";
        }
    }
};

class FinanceManager {
private:
    vector<Wallet*> wallets;

public:
    void addWallet(Wallet* wallet) {
        wallets.push_back(wallet);
    }

    void showReports(string period) {
        cout << " REPORT [" << period << "] ";

        for (auto wallet : wallets) {
            cout << "\n" << wallet->getName() << ": ";

            for (auto& exp : wallet->getExpenses()) {
                if (exp.period == period) {
                    cout << exp.category
                        << " - $" << exp.amount << endl;
                }
            }
        }
    }
    void top3Expenses(string period) {
        vector<double> all;

        for (auto wallet : wallets) {
            for (auto& exp : wallet->getExpenses()) {
                if (exp.period == period) {
                    all.push_back(exp.amount);
                }
            }
        }
        sort(all.rbegin(), all.rend());

        cout << "Top 3 expenses [" << period << "]:";

        for (int i = 0; i < min(3, (int)all.size()); i++) {
            cout << i + 1 << ". $" << all[i] << endl;
        }
    }

    void saveReportToFile(string filename, string period) {
        ofstream file(filename);

        file << "REPORT [" << period << "]";

        for (auto wallet : wallets) {
            file << " " << wallet->getName() << ":";

            for (auto& exp : wallet->getExpenses()) {
                if (exp.period == period) {
                    file << exp.category
                        << " - $" << exp.amount << endl;
                }
            }
        }

        file.close();
        cout << "Saved to file";
    }
};

int main() {
    FinanceManager manager;

    DebitCard debit("Debit Card", 1000);
    CreditCard credit("Credit Card", 2000);

    manager.addWallet(&debit);
    manager.addWallet(&credit);
    debit.deposit(500);
    debit.spend(200, "Food", "week");
    debit.spend(150, "Transport", "week");
    debit.spend(300, "Shopping", "month");

    credit.spend(400, "Electronics", "month");

    debit.showBalance();
    credit.showBalance();

    manager.showReports("week");
    manager.showReports("month");

    manager.top3Expenses("week");
    manager.top3Expenses("month");

    manager.saveReportToFile("report.txt", "month");

    return 0;
}
