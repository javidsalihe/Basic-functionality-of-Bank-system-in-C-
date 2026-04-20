#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <iostream>
#include "Bank.h"
#include "Customer.h"
#include "Entity.h"
#include "FileManager.h"

enum class AccountStatus {
    Open,
    Closed,
    Suspended,
    Blocked
};


class Account : public  Entity{
private:
    int m_account_number;
    Bank m_bank; // bank details
    Customer m_customer; // customer
    double m_balance;
    std::string m_open_account_date;
    AccountStatus m_account_status;
    static int m_last_account_number;
    FileManager m_file_manager;

public:
    // constructor
    Account();
    Account( Bank bank,Customer customer, double balance, std::string open_date, AccountStatus status);

    // setter und getter
    void setBank(Bank bank);
    void setCustomer(Customer customer);
    void setBalance(double balance);
    void setOpenAccountDate(std::string date);
    void setAccountStatus(AccountStatus account_status);
    Bank getBank() const;
    Customer getCustomer() const;
    double getBalance() const;
    std::string getOpenAccountDate() const;
    AccountStatus getAccountStatus() const;

    // extra methods
    void readLastIdFromFile() override;
    void inputDetails() override;
    void saveToFile() const override;  // Überschreibt die Methode von Entity
    void openNewAccount();
    void fileExistOrNot() const override; // Überschreibt die Methode von Entity
    void list() override;
    void deleteAccount();
    void closeAccount();
    void suspendAccount();
    void blockAccount();

    int getAccountNumber() const;

    static std::string accountStatusToString(AccountStatus status);
    static AccountStatus stringToAccountStatus(const std::string& status);

    friend std::istream& operator>>(std::istream& is, Account& account) {
        std::string statusStr;
        is >> account.m_account_number
           >> account.m_bank
           >> account.m_customer
           >> account.m_balance
           >> account.m_open_account_date
           >> statusStr; // Lies den Account-Status als String

        account.m_account_status = Account::stringToAccountStatus(statusStr); // String zu Enum umwandeln

        return is;
    }
    friend std::ostream& operator<<(std::ostream& os, const Account& account) {
        os << account.getAccountNumber() << " "
           << account.getBank() << " "
           << account.getCustomer() << " "
           << account.getBalance() << " "
           << account.getOpenAccountDate() << " "
           << Account::accountStatusToString(account.getAccountStatus()); // Enum zu String umwandeln
        return os;
    }


};

#endif // ACCOUNT_H

