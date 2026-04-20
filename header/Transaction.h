#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "Account.h"
#include "Entity.h"

class Transaction : public Entity{
    private:
private:
    int m_transaction_id;
    Account m_from_account;
    Account m_to_account;
    double m_amount;
    std::string m_transaction_date;
    std::string m_transaction_type;
    static int m_last_transaction_id;
public:
    Transaction();
    Transaction(Account from, Account to, double amount, std::string date, std::string type);

    int getAccountNumber() const; // Getter für Kontonummer

    int getTransactionId() const;

    Account getFromAccount() const;

    Account getToAccount() const;

    double getAmount() const;

    std::string getTransactionDate() const;

    std::string getTransactionType() const;

    void setTransactionId(int id);

    void setFromAccount(Account from);

    void setToAccount(Account to);

    void setAmount(double amount);

    void setTransactionDate(std::string date);

    void setTransactionType(std::string type);

    void readLastIdFromFile() override;

    void inputDetails() override;
    void saveToFile() const override;
    void fileExistOrNot() const override;
    void list() override;
    void deposit();
    void withdraw();
    void transfer();
    void checkBalance();


    friend std::istream& operator>>(std::istream& is, Transaction& transaction) {
        return is >> transaction.m_transaction_id >> transaction.m_from_account >> transaction.m_to_account >> transaction.m_amount >> transaction.m_transaction_date >> transaction.m_transaction_type;
    }

    friend std::ostream& operator<<(std::ostream& os, const Transaction& transaction) {
        os << transaction.getTransactionId() << " "
        << transaction.getFromAccount() << " "
        << transaction.getToAccount() << "  "
        << transaction.getAmount() << "  "
        << transaction.getTransactionDate() << " "
        << transaction.getTransactionType();
        return os;
    }
};

#endif // TRANSACTION_H

