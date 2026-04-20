#include "../header/Account.h"
#include <fstream>

int Account::m_last_account_number = 0;

std::string Account::accountStatusToString(AccountStatus status) {
    switch (status) {
        case AccountStatus::Open: return "open";
        case AccountStatus::Closed: return "closed";
        case AccountStatus::Suspended: return "suspended";
        case AccountStatus::Blocked: return "blocked";
        default: return "unknown";
    }
}
AccountStatus Account::stringToAccountStatus(const std::string& status) {
    if (status == "open") return AccountStatus::Open;
    if (status == "closed") return AccountStatus::Closed;
    if (status == "suspended") return AccountStatus::Suspended;
    if (status == "blocked") return AccountStatus::Blocked;
    return AccountStatus::Open;  // Default-Wert
}

//  Funktionen zum Laden der Banken und Kunden aus Dateien
std::vector<Bank> loadBanksFromFile(const std::string& filename) {
    std::vector<Bank> banks;
    std::ifstream infile(filename);
    if (infile) {
        Bank bank;
        while (infile >> bank) { // Annahme: operator>> für Bank ist definiert
            banks.push_back(bank);
        }
    }
    return banks;
}
std::vector<Customer> loadCustomersFromFile(const std::string& filename) {
    std::vector<Customer> customers;
    std::ifstream infile(filename);
    if (infile) {
        Customer customer;
        while (infile >> customer) { // Annahme: operator>> für Customer ist definiert
            customers.push_back(customer);
        }
    }
    return customers;
}

// Default constructor
Account::Account() : m_account_number(0), m_balance(0.0), m_open_account_date(""), m_account_status(AccountStatus::Open){
    readLastIdFromFile();
}
// Parameterized constructor
Account::Account(Bank bank, Customer customer, double balance, std::string date, AccountStatus status)
    :m_customer(customer), m_bank(bank), m_balance(balance), m_open_account_date(date), m_account_status(AccountStatus::Open) {
    m_account_number = ++m_last_account_number;
}

// setter and getter implamintation
void Account::setBank(Bank bank) {
    m_bank = bank;
}
void Account::setCustomer(Customer customer) {
    m_customer = customer;
}
void Account::setBalance(double balance) {
    m_balance = balance;
}
void Account::setOpenAccountDate(std::string date) {
    m_open_account_date = date;
}
void Account::setAccountStatus(AccountStatus status) {
    m_account_status = status;  // Direkt den übergebenen Status zuweisen
}
Bank Account::getBank() const {
    return m_bank;
}
Customer Account::getCustomer() const {
    return m_customer;
}
double Account::getBalance() const {
    return m_balance;
}
std::string Account::getOpenAccountDate() const {
    return m_open_account_date;
}
AccountStatus Account::getAccountStatus() const {
    return m_account_status;
}

// other implemintaion
void Account::fileExistOrNot() const {
    FileManager file_manager("data/account.data");
    if (!file_manager.FileExists())
        std::cout << "Keine account Daten gefunden!. Eine neue Datei wird erstellt.\n";

}
void Account::readLastIdFromFile() {
    std::ifstream infile("data/account.data");
    int id;
    Bank bank;
    Customer customer;
    double balance;
    std::string date;
    std::string status_str;  // Den Status als string einlesen
    while (infile >> id >> bank >> customer >> balance >> date >> status_str) {
        // Umwandlung des Status-Strings in den enum-Wert
        AccountStatus status = stringToAccountStatus(status_str);

        m_last_account_number = id;
    }
    infile.close();
}
void Account::inputDetails() {
    std::vector<Bank> banks = loadBanksFromFile("data/bank.data");
    std::vector<Customer> customers = loadCustomersFromFile("data/customer.data");
    int bank_index, customer_index;
    double balance;
    std::string date, status;

    // Banken anzeigen
    std::cout << "verfügbar banken:" << std::endl;
    for (size_t i = 0 ; i < banks.size(); i++) {
        std::cout << i + 1 << ")  " << banks[i].getBankName() << std::endl;
    }

    // Bank auswählen
    std::cout << "Wählen Sie eine Bank (Nummer eingeben): ";
    std::cin >> bank_index;

    if (bank_index < 1 || bank_index > banks.size()) {
        std::cout << "Ungültige Auswahl!\n";
        return;
    }
    Bank bank = banks[bank_index - 1];
    setBank(bank);

    // Kunden anzeigen
    std::cout << "Verfügbare Kunden:\n";
    for (size_t i = 0; i < customers.size(); ++i) {
        std::cout << i + 1 << ")  " << customers[i].getCustomerFirstName() << std::endl;
    }

    // Kunde auswählen
    std::cout << "Wählen Sie einen Kunden (Nummer eingeben): ";
    std::cin >> customer_index;
    if (customer_index < 1 || customer_index > customers.size()) {
        std::cout << "Ungültige Auswahl!\n";
        return;
    }
    Customer customer = customers[customer_index - 1];
    setCustomer(customer);

    std::cout << "Geben Sie das Anfangsguthaben ein: ";
    std::cin >> balance;
    setBalance(balance);

    std::cout << "Geben Sie das Eröffnungsdatum ein (YYYY-MM-DD): ";
    std::cin >> date;
    setOpenAccountDate(date);

    setAccountStatus(AccountStatus::Open);
}
void Account::saveToFile() const {
    std::ofstream outfile("data/account.data", std::ios::app);
    if (!outfile) {
        std::cout << "Fehler beim Öffnen der Datei!\n";
        return;
    }

    // Konvertiere den AccountStatus in einen String
    std::string statusStr = accountStatusToString(m_account_status);

    // Hier wird der Operator<< für Bank und Customer aufgerufen
    outfile << m_account_number << " "
            << m_bank << " "  // Ruft operator<< für Bank auf
            << m_customer << " "  // Ruft operator<< für Customer auf
            << m_balance << " "
            << m_open_account_date << " "
            << statusStr << "\n";  // AccountStatus als String speichern

    outfile.close();
    std::cout << "Neuer Account gespeichert!\n";
}
void Account::openNewAccount() {
    readLastIdFromFile();
    inputDetails();
    m_account_number = ++m_last_account_number;
    saveToFile();
}
void Account::list() {
    fileExistOrNot();
    std::ifstream infile("data/account.data");
    int id;
    Bank bank;
    Customer customer;
    double balance;
    std::string open_account_date, account_status;
    std::cout << "\n🏦 account-Liste:\n";
    while (infile >> id >> bank >> customer >> balance >> open_account_date >> account_status) {
        std::cout <<
            "ID: " << id <<
            " | Bank: " << bank <<
            " | Customer: " << customer <<
            " | Balance: " << balance <<
            " | Open account date: " << open_account_date <<
            " |status: " << account_status <<
            "\n";
    }
    infile.close();
}
void Account::deleteAccount() {
    int id;
    std::cout << "Geben Sie die Account-ID ein, die gelöscht werden soll: ";
    std::cin >> id;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;
    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == id) {
            found = true;
        } else {
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data");

    if (found) {
        std::cout << "Account erfolgreich gelöscht!\n";
    } else {
        std::cout << "Account nicht gefunden!\n";
    }
}
void Account::blockAccount() {
    int id;
    std::cout << "Geben Sie die Account-ID ein, die blocked werden soll: ";
    std::cin >> id;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data"); // استفاده از temp-account.data

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;
    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == id) {
            c_account_status = "blocked";
            found = true;
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n"; // تغییر وضعیت در فایل موقت
        } else {
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data"); // استفاده از temp-account.data

    if (found) {
        std::cout << "Account erfolgreich blocked!\n";
    } else {
        std::cout << "Account nicht gefunden!\n";
    }
}
void Account::suspendAccount() {
    int id;
    std::cout << "Geben Sie die Account-ID ein, die suspended werden soll: ";
    std::cin >> id;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data"); // استفاده از temp-account.data

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;
    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == id) {
            c_account_status = "suspended";
            found = true;
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        } else {
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data"); // استفاده از temp-account.data

    if (found) {
        std::cout << "Account erfolgreich suspended!\n";
    } else {
        std::cout << "Account nicht gefunden!\n";
    }
}
void Account::closeAccount() {
    int id;
    std::cout << "Geben Sie die Account-ID ein, die closed werden soll: ";
    std::cin >> id;

    std::ifstream infile("data/account.data");
    std::ofstream tempFile("data/temp-account.data");

    int cid;
    Bank c_bank;
    Customer c_customer;
    double c_balance;
    std::string c_open_account_date, c_account_status;
    bool found = false;
    while (infile >> cid >> c_bank >> c_customer >> c_balance >> c_open_account_date >> c_account_status) {
        if (cid == id) {
            c_account_status = "closed";
            found = true;
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        } else {
            tempFile << cid << " " << c_bank << " " << c_customer << " " << c_balance << " " << c_open_account_date << " " << c_account_status << "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/account.data");
    rename("data/temp-account.data", "data/account.data");

    if (found) {
        std::cout << "Account erfolgreich closed!\n";
    } else {
        std::cout << "Account nicht gefunden!\n";
    }
}



