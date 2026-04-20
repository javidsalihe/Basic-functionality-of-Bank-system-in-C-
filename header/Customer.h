#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>
#include "Entity.h"
#include "FileManager.h"

class Customer : public Entity{
private:
    long m_customer_id;
    std::string m_customer_first_name;
    std::string m_customer_last_name;
    std::string m_customer_email;
    std::string m_customer_date_of_birth;
    std::string m_customer_address;
    static int m_last_customer_id;
    FileManager m_file_manager;

public:
    Customer();
    Customer(int customer_id, const std::string &first_name, const std::string &last_name, const std::string &email,
             const std::string &birthday, const std::string &address);

    // setter methode
    void setCustomerFirstName(const std::string &first_name);
    void setCustomerLastName(const std::string &last_name);
    void setCustomerEmail(const std::string &email);
    void setCustomerBirthDay(const std::string &date_of_birth);
    void setCustomerAddress(const std::string &address);

    //getter methode
    int getCustomerId() const;
    std::string getCustomerFirstName() const;
    std::string getCustomerLastName() const;
    std::string getCustomerEmail() const;
    std::string getCustomerBirthDay() const;
    std::string getCustomerAddress() const;


    void saveToFile() const override;  // Überschreibt Entity-Methode
    void fileExistOrNot() const override; // Überschreibt die Methode von Entity
    void inputDetails() override;
    void readLastIdFromFile() override;
    void newCustomer();
    void printInfo();
    void list() override;
    void deleteCustomer();

    friend std::istream& operator>>(std::istream& is, Customer& customer) {
        return is >> customer.m_customer_id >> customer.m_customer_first_name >> customer.m_customer_last_name >> customer.m_customer_email >> customer.m_customer_date_of_birth >> customer.m_customer_address;
    }

    friend std::ostream& operator<<(std::ostream& os, const Customer& customer) {
        os << customer.getCustomerId() << " " << customer.getCustomerFirstName() << " " << customer.getCustomerLastName() << "  " << customer.getCustomerEmail() << " " << customer.getCustomerBirthDay() << " " << customer.getCustomerAddress();
        return os;
    }
};

#endif // CUSTOMER_H

