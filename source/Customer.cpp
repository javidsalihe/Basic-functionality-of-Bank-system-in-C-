#include "../header/Customer.h"
#include <fstream>

int Customer::m_last_customer_id = 0;


Customer::Customer(): m_customer_id(0), m_customer_first_name(""), m_customer_last_name(""), m_customer_email(""), m_customer_date_of_birth("") , m_customer_address("") {
    readLastIdFromFile();
}
Customer::Customer(int customer_id,const std::string &first_name,const std::string &last_name,const std::string &email,const std::string &birthday,const std::string &address)
    : m_customer_id(customer_id),m_customer_first_name(first_name),m_customer_last_name(last_name),m_customer_email(email), m_customer_date_of_birth(birthday),m_customer_address(address){}

void Customer::setCustomerFirstName(const std::string &first_name) {
    if (first_name.empty()) {
        std::cout << "No first name." << std::endl;
        return;
    }
    m_customer_first_name = first_name;
}
void Customer::setCustomerLastName(const std::string &last_name) {
    if (last_name.empty()) {
        std::cout << "No last name." << std::endl;
        return;
    }
    m_customer_last_name = last_name;
}
void Customer::setCustomerEmail(const std::string &email) {
        if (email.empty()) {
            std::cout << "No email." << std::endl;
            return;
        }
        m_customer_email = email;
}
void Customer::setCustomerBirthDay(const std::string &date_of_birth) {
    if (date_of_birth.empty()) {
        std::cout << "No date of birth." << std::endl;
        return;
    }
    m_customer_date_of_birth = date_of_birth;
}
void Customer::setCustomerAddress(const std::string &address) {
    if (address.empty()) {
        std::cout << "No address." << std::endl;
        return;
    }
    m_customer_address = address;
}


int Customer::getCustomerId() const{
    return m_customer_id;
}
std::string Customer::getCustomerFirstName() const {
    return m_customer_first_name;
}
std::string Customer::getCustomerLastName() const {
    return m_customer_last_name;
}
std::string Customer::getCustomerEmail() const {
    return m_customer_email;
}
std::string Customer::getCustomerBirthDay() const {
    return m_customer_date_of_birth;
}
std::string Customer::getCustomerAddress() const {
    return m_customer_address;
}

void Customer::fileExistOrNot() const {
    FileManager file_manager("data/customer.data");
    if (!file_manager.FileExists())
        std::cout << "Keine Kunden Daten gefunden!. Eine neue Datei wird erstellt.\n";
}
void Customer::saveToFile() const {
    FileManager file_manager("data/customer.data");
    std::string data = std::to_string(m_customer_id) + " " + m_customer_first_name + " " + m_customer_last_name + " " + m_customer_email + " " + m_customer_date_of_birth + " " + m_customer_address;
    if (file_manager.writeData(data)) {
        std::cout << "Neue Customer gespeichert!\n";
    } else {
        std::cout << "Fehler beim Öffnen der Datei!\n";
    }
}
void Customer::inputDetails() {

    long  id;
    std::string first_name,last_name,date_of_birth,email,address;

    std::cout << "Geben Sie Ihren Vornamen ein:  ";
    std::getline(std::cin, first_name);
    setCustomerFirstName(first_name);

    std::cout << "Geben Sie Ihren Nachnamen ein:  ";
    std::getline(std::cin, last_name);
    setCustomerLastName(last_name);

    std::cout << "Geben Sie Ihr Geburtsdatum ein:  ";
    std::getline(std::cin, date_of_birth);
    setCustomerBirthDay(date_of_birth);

    std::cout << "Geben Sie Ihre E-Mail-Adresse ein:  ";
    std::getline(std::cin, email);
    setCustomerEmail(email);

    std::cout << "Geben Sie Ihre Adresse ein:  ";
    std::getline(std::cin, address);
    setCustomerAddress(address);


}
void Customer::readLastIdFromFile() {
    std::ifstream infile("data/customer.data");
    int id;
    std::string first_name, last_name, email ,birthday, address;
    while (infile >> id >> first_name >> last_name >> email >> birthday >> address) {
        m_last_customer_id = id;
    }
    infile.close();
}
void Customer::newCustomer() {
    readLastIdFromFile();
    inputDetails();
    m_customer_id = ++m_last_customer_id;
    saveToFile();
}
void Customer::list() {
    fileExistOrNot();

    FileManager fileManager("data/customer.data");
    std::vector<Customer> customers;

    if (fileManager.readData(customers)){
        std::cout << "\n🏦 Kunden-Liste:\n";
        for (const auto& customer : customers) {
            std::cout << "ID: " << customer.getCustomerId() <<
                " | First Name: " << customer.getCustomerFirstName() <<
                    " | Last Name: " << customer.getCustomerLastName() <<
                        " | Email: " << customer.getCustomerEmail() <<
                            " | birthday: " << customer.getCustomerBirthDay()  <<
                                " | Address: " << customer.getCustomerAddress() <<
                                    "\n";
        }
    } else {
        std::cout << "Fehler beim Laden der Kundendaten!\n";
    }
}

void Customer::deleteCustomer() {
    int id;
    std::cout << "Geben Sie die Kunden-ID ein, die gelöscht werden soll: ";
    std::cin >> id;

    std::ifstream infile("data/customer.data");
    std::ofstream tempFile("data/temp.data");

    int cid;
    std::string c_first_name, c_last_name , c_email ,  c_birthday, c_address;
    bool found = false;
    while (infile >> cid >> c_first_name >> c_last_name >> c_email >> c_birthday >> c_address) {
        if (cid == id) {
            found = true;
        } else {
            tempFile << cid << " " << c_first_name << " " << c_last_name << " " << c_email << " " << c_birthday << " " << c_address << "\n";
        }
    }

    infile.close();
    tempFile.close();
    remove("data/customer.data");
    rename("data/temp.data", "data/customer.data");

    if (found) {
        std::cout << "Kunde erfolgreich gelöscht!\n";
    } else {
        std::cout << "Kunde nicht gefunden!\n";
    }
}

