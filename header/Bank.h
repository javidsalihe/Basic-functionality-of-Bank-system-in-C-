#ifndef BANK_H
#define BANK_H

#include <string>
#include <fstream>
#include "Entity.h"
#include "FileManager.h"

class Bank : public Entity {
private:
    int m_bank_id;
    std::string m_bank_name;
    std::string m_bank_address;
    std::string m_bank_branch;
    static int m_last_bank_id;
    FileManager m_file_manager;

public:
    // Constructors
    Bank();
    Bank(int bank_id, const std::string &bank_name, const std::string &bank_address, const std::string &bank_branch);

    // Getter methods
    int getBankId() const;
    std::string getBankName() const;
    std::string getBankAddress() const;
    std::string getBankBranch() const;

    // Setter methods
    void setBankName(const std::string &bank_name);
    void setBankAddress(const std::string &bank_address);
    void setBankBranch(const std::string &bank_branch);

    // Extra Methods
    void inputDetails() override;
    void saveToFile() const override;  // Überschreibt die Methode von Entity
    void fileExistOrNot() const override; // Überschreibt die Methode von Entity
    void readLastIdFromFile() override;
    void newBank();
    void deleteBank() const;
    void list() override;

    friend std::istream& operator>>(std::istream& is, Bank& bank) {
         is >> bank.m_bank_id >> bank.m_bank_name >> bank.m_bank_address >> bank.m_bank_branch;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Bank& bank) {
        os << bank.getBankId() << " " << bank.getBankName() << " " << bank.getBankAddress() << " " << bank.getBankBranch();
        return os;
    }

};

#endif // BANK_H
