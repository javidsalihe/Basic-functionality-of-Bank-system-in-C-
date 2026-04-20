#include "../header/Transaction.h"
#include <fstream>
#include <iostream>

int Transaction::m_last_transaction_id = 0;

// Standardkonstruktor
Transaction::Transaction() : m_transaction_id(0), m_amount(0.0), m_transaction_date(""), m_transaction_type("Transfer") {
    readLastIdFromFile();
}

// Parameterisierter Konstruktor
Transaction::Transaction(Account from, Account to, double amount, std::string date, std::string type)
    : m_from_account(from), m_to_account(to), m_amount(amount), m_transaction_date(date), m_transaction_type(type) {
    m_transaction_id = ++m_last_transaction_id;
}



// Getter-Methoden
int Account::getAccountNumber() const {
    return m_account_number;
}

int Transaction::getTransactionId() const {
    return m_transaction_id;
}
Account Transaction::getFromAccount() const {
    return m_from_account;
}
Account Transaction::getToAccount() const {
    return m_to_account;
}
double Transaction::getAmount() const {
    return m_amount;
}
std::string Transaction::getTransactionDate() const {
    return m_transaction_date;
}
std::string Transaction::getTransactionType() const {
    return m_transaction_type;
}

// Setter-Methoden
void Transaction::setTransactionId(int id) {
    m_transaction_id = id;
}
void Transaction::setFromAccount(Account from) {
    m_from_account = from;
}
void Transaction::setToAccount(Account to) {
    m_to_account = to;
}
void Transaction::setAmount(double amount) {
    m_amount = amount;
}
void Transaction::setTransactionDate(std::string date) {
    m_transaction_date = date;
}
void Transaction::setTransactionType(std::string type) {
    m_transaction_type = type;
}
void Transaction::fileExistOrNot() const {
    std::ifstream infile("data/transaction.data");
    if (!infile) {
        std::cout << "Keine transation Daten gefunden!\n";
        return;
    }
}


std::vector<Account> loadAccountsFromFile(const std::string& filename) {
    std::vector<Account> accounts;
    std::ifstream infile(filename);
    if (infile) {
        Account account;
        while (infile >> account) {
            accounts.push_back(account);
        }
    }
    return accounts;
}
void Transaction::readLastIdFromFile() {
    std::ifstream infile("data/transaction.data");
    if (!infile) {
        std::cout << "Keine vorhandenen Transaktionsdaten gefunden!\n";
        return;
    }

    int id, from_account_id, to_account_id;
    double amount;
    std::string date, type;

    while (infile >> id >> from_account_id >> to_account_id >> amount >> date >> type) {
        m_last_transaction_id = id;
    }
    infile.close();
}
void Transaction::saveToFile() const {
    std::ofstream outfile("data/transaction.data", std::ios::app);
    if (!outfile) {
        std::cout << "Fehler beim Öffnen der Datei!\n";
        return;
    }

    outfile << m_transaction_id << " "
            << m_from_account.getAccountNumber() << " "  // Nur die ID speichern
            << m_to_account.getAccountNumber() << " "
            << m_amount << " "
            << m_transaction_date << " "
            << m_transaction_type << "\n";

    outfile.close();
    std::cout << "Transaktion gespeichert!\n";
}

void Transaction::list() {
    fileExistOrNot(); // Check if the file exists

    std::ifstream infile("data/transaction.data");
    int transaction_id, from_account, to_account;
    double amount;
    std::string date, type;

    std::cout << "\n🏦 Transaktions-Liste:\n";
    while (infile >> transaction_id >> from_account >> to_account >> amount >> date >> type) {
        std::cout <<
            "Transaktion-ID: " << transaction_id <<
            " | Von Konto: " << from_account <<
            " | Zu Konto: " << to_account <<
            " | Betrag: " << amount <<
            " | Datum: " << date <<
            " | Typ: " << type <<
            "\n";
    }
    infile.close();
}

void Transaction::inputDetails() {

    std::vector<Account> accounts = loadAccountsFromFile("data/account.data");

    int transaction_index;
    Account from_account;
    Account to_account;
    double amount;
    std::string transaction_date;
    std::string transaction_type;

    // account anzeigen
    std::cout << "verfügbar account:" << std::endl;
    for (size_t i = 0 ; i < accounts.size(); i++) {
        std::cout << i + 1 << ")  " << accounts[i].getCustomer() << std::endl;
    }

    // account auswählen
    std::cout << "Wählen Sie eine Account, der von senden (Nummer eingeben): ";
    std::cin >> transaction_index;

    if (transaction_index < 1 || transaction_index > accounts.size()) {
        std::cout << "Ungültige Auswahl!\n";
        return;
    }
    Account account = accounts[transaction_index - 1];
    setFromAccount(account);

    // account auswählen
    std::cout << "Wählen Sie eine Account, TO (Nummer eingeben): ";
    std::cin >> transaction_index;

    if (transaction_index < 1 || transaction_index > accounts.size()) {
        std::cout << "Ungültige Auswahl!\n";
        return;
    }
    Account accountTo = accounts[transaction_index - 1];
    setToAccount(accountTo);

    std::cout << "Geben Sie das Amount ein: ";
    std::cin >> amount;
    setAmount(amount);

    std::cout << "Geben Sie das datum ein (YYYY-MM-DD): ";
    std::cin >> transaction_date;
    setTransactionDate(transaction_date);

    setTransactionType("Transaction");
}


void Transaction::deposit() {
    int account_id;
    double amount;
    std::cout << "Geben Sie die Konto-ID ein: ";
    std::cin >> account_id;
    std::cout << "Geben Sie den Betrag ein: ";
    std::cin >> amount;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;

    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == account_id) {
            c_balance += amount;  // موجودی را افزایش بده
            found = true;
        }
        tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data");

    if (found) {
        std::cout << "Einzahlung erfolgreich!\n";
    } else {
        std::cout << "Konto nicht gefunden!\n";
    }
}
void Transaction::withdraw() {
    int account_id;
    double amount;
    std::cout << "Geben Sie die Konto-ID ein: ";
    std::cin >> account_id;
    std::cout << "Geben Sie den Betrag ein: ";
    std::cin >> amount;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;

    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == account_id) {
            if (c_balance < amount) {
                std::cout << "Nicht genügend Guthaben!\n";
                tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
                continue;
            }
            c_balance -= amount;  // موجودی را کاهش بده
            found = true;
        }
        tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data");

    if (found) {
        std::cout << "Abhebung erfolgreich!\n";
    } else {
        std::cout << "Konto nicht gefunden!\n";
    }
}

void Transaction::transfer() {
    int from_id, to_id;
    double amount;
    std::cout << "Geben Sie die ID des Absenders ein: ";
    std::cin >> from_id;
    std::cout << "Geben Sie die ID des Empfängers ein: ";
    std::cin >> to_id;
    std::cout << "Geben Sie den Betrag ein: ";
    std::cin >> amount;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool senderFound = false, receiverFound = false;
    double senderBalance = 0;

    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == from_id) {
            if (c_balance < amount) {
                std::cout << "Nicht genügend Guthaben beim Sender!\n";
                tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
                continue;
            }
            c_balance -= amount;  // کاهش موجودی فرستنده
            senderBalance = c_balance;
            senderFound = true;
        }
        if (cid == to_id) {
            c_balance += amount;  // افزایش موجودی گیرنده
            receiverFound = true;
        }
        tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data");

    if (senderFound && receiverFound) {
        std::cout << "Überweisung erfolgreich!\n";
    } else {
        std::cout << "Fehler: Konto nicht gefunden!\n";
    }
}

void Transaction::checkBalance() {
    int account_id;
    std::cout << "Geben Sie die Konto-ID ein: ";
    std::cin >> account_id;

    std::ifstream infile("data/account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;

    bool found = false;
    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == account_id) {
            std::cout << "Ihr aktuelles Guthaben beträgt: " << c_balance << "€\n";
            found = true;
            break;
        }
    }

    infile.close();

    if (!found) {
        std::cout << "Konto nicht gefunden!\n";
    }
}

