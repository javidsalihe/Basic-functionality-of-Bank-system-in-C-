#include "../header/Bank.h"
#include <fstream>
#include <iostream>


int Bank::m_last_bank_id = 0;

// Default constructor
Bank::Bank() : m_bank_id(0), m_bank_name(""), m_bank_address(""), m_bank_branch("") {
    readLastIdFromFile();
}
// Parameterized constructor
Bank::Bank(int bank_id, const std::string &bank_name, const std::string &bank_address, const std::string &bank_branch)
    : m_bank_id(bank_id), m_bank_name(bank_name), m_bank_address(bank_address), m_bank_branch(bank_branch) {}

// Getter methods
int Bank::getBankId() const {
    return m_bank_id;
}
std::string Bank::getBankName() const {
    return m_bank_name;
}
std::string Bank::getBankAddress() const {
    return m_bank_address;
}
std::string Bank::getBankBranch() const {
    return m_bank_branch;
}

// Setter methods
void Bank::setBankName(const std::string &bank_name) {
    if (bank_name.empty()) {
        std::cout << "Fehler: Der Bankname darf nicht leer sein!\n";
        return;
    }
    m_bank_name = bank_name;
}
void Bank::setBankAddress(const std::string &bank_address) {
    if (bank_address.empty()) {
        std::cout << "Fehler: Die Adresse darf nicht leer sein!\n";
        return;
    }
    m_bank_address = bank_address;
}
void Bank::setBankBranch(const std::string &bank_branch) {
    if (bank_branch.empty()) {
        std::cout << "Fehler: Die Filiale darf nicht leer sein!\n";
        return;
    }
    m_bank_branch = bank_branch;
}

void Bank::fileExistOrNot() const {
    FileManager file_manager("data/bank.data");
    if (!file_manager.FileExists())
        std::cout << "Keine Bankdaten gefunden. Eine neue Datei wird erstellt.\n";
    }

void Bank::inputDetails() {
    std::string bank_name, bank_address, bank_branch;

    std::cout << "Bank Name eingeben: ";
    std::getline(std::cin, bank_name);
    setBankName(bank_name);

    std::cout << "Adresse eingeben: ";
    std::getline(std::cin, bank_address);
    setBankAddress(bank_address);

    std::cout << "Welche Filiale : ";
    std::getline(std::cin, bank_branch);
    setBankBranch(bank_branch);
}
void Bank::saveToFile() const {
    FileManager file_manager("data/bank.data");
    std::string data = std::to_string(m_bank_id) + " " + m_bank_name + " " + m_bank_address + " " + m_bank_branch;
    if (file_manager.writeData(data)) {
        std::cout << "Neue Bank gespeichert!\n";
    } else {
        std::cout << "Fehler beim Speichern der Bank!\n";
    }
}
void Bank::readLastIdFromFile() {
    std::ifstream infile("data/bank.data");
    int id;
    std::string name, address, branch;
    while (infile >> id >> name >> address >> branch) {
        m_last_bank_id = id;
    }
    infile.close();
}
void Bank::newBank() {
        readLastIdFromFile();
        inputDetails();
        m_bank_id = ++m_last_bank_id;
        saveToFile();
    }
void Bank::deleteBank() const {

    int bank_id;
    std::cout << "geben Sie bitte die Bank-ID ein, die gelöscht werden soll: ";
    std::cin >> bank_id;

    std::ifstream infile("data/bank.data");
    std::ofstream tempFile("data/temp-bank.data");

    int c_id;
    std::string c_bank_name, c_bank_address , c_branch;
    bool found = false;
    while (infile >> c_id >> c_bank_name >> c_bank_address >> c_branch) {
        if (c_id == bank_id) {
            found = true;
        } else {
            tempFile << c_id << " " << c_bank_name << " " << c_bank_address << " " << c_branch <<  "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/bank.data");
    rename("data/temp-bank.data", "data/bank.data");

    if (found) {
        std::cout << "Bank erfolgreich gelöscht!\n";
    } else {
        std::cout << "Bank nicht gefunden!\n";
    }

}
void Bank::list() {
    fileExistOrNot();

    FileManager fileManager("data/bank.data");
    std::vector<Bank> banks;

    if (fileManager.readData(banks)){
        std::cout << "\n🏦 Bank-Liste:\n";
        for (const auto& bank : banks) {
            std::cout << "ID: " << bank.getBankId() << " | Name: " << bank.getBankName() << " | Adresse: " << bank.getBankAddress() << " | Filiale: " << bank.getBankBranch() << "\n";
        }
    } else {
        std::cout << "Fehler beim Laden der Bankdaten!\n";
    }
}


