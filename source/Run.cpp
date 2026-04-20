#include <iostream>
#include "../header/Run.h"
#include "../header/Bank.h"
#include "../header/Account.h"
#include "../header/Transaction.h"
#include "../header/Customer.h"

void ensureDataFilesExist() {
    std::string dataPath = "data";

    if (!std::filesystem::exists(dataPath)) {
        std::filesystem::create_directory(dataPath);
    }

    std::vector<std::string> files = {"bank.data", "customer.data", "transaction.data", "account.data"};
    for (const auto& file : files) {
        std::string filePath = dataPath + "/" + file;
        if (!std::filesystem::exists(filePath)) {
            std::ofstream outfile(filePath);
            outfile.close();
        }
    }
}

void runSystem() {

    int choice;
    Bank* bank = nullptr;
    if (bank == nullptr) bank = new Bank();

    Customer* customer = nullptr;
    if (customer == nullptr) customer = new Customer();

    Account* account = new Account();
    if (account == nullptr) account = new Account();

    Transaction* transaction = new Transaction();
    if (transaction == nullptr) transaction = new Transaction();

    do {
        std::cout << "\n🏦 BANK SYSTEM MENU\n\n";
        std::cout << "-------Bank Bereich----------\n\n";
        std::cout << "1. Neue Bank hinzufügen\n";
        std::cout << "2. Alle Banken anzeigen\n";
        std::cout << "3. Bank löchen\n";
        std::cout << "--------------------------\n\n";

        std::cout << "-------Kunde bereich----------\n\n";
        std::cout << "4. Neue kunde hinzufügen\n";
        std::cout << "5. Alle kunde anzeigen\n";
        std::cout << "6. kunde löchen\n";
        std::cout << "---------------------------\n\n";

        std::cout << "-------Account bereich----------\n\n";
        std::cout << "7. Neue Account hinzufügen\n";
        std::cout << "8. Alle Account anzeigen\n";
        std::cout << "9. Account löchen\n";

        std::cout << "10. Account blocked\n";
        std::cout << "11. Account suspended\n";
        std::cout << "12. Account closed\n";

        std::cout << "---------------------------\n\n";

        std::cout << "-------Transaktion bereich----------\n\n";
        std::cout << "13. Einzahlung\n";
        std::cout << "14. Auszahlung\n";
        std::cout << "15. Überweisung\n";
        std::cout << "16. Kontostand prüfen\n";
        std::cout << "---------------------------\n\n";

        std::cout << "20. Programm beenden\n";
        std::cout << "Wähle eine Option: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1: bank->newBank(); break;
            case 2: bank->list(); break;
            case 3: bank->deleteBank(); break;
            case 4: customer->newCustomer(); break;
            case 5: customer->list(); break;
            case 6: customer->deleteCustomer(); break;
            case 7: account->openNewAccount(); break;
            case 8: account->list(); break;
            case 9: account->deleteAccount(); break;
            case 10: account->blockAccount(); break;
            case 11: account->suspendAccount(); break;
            case 12: account->closeAccount(); break;
            case 13: transaction->deposit(); break;
            case 14: transaction->withdraw(); break;
            case 15: transaction->transfer(); break;
            case 16: transaction->checkBalance(); break;
            case 20: std::cout << "Programm wird beendet...\n"; break;
            default: std::cout << "Ungültige Eingabe!\n";
        }
    } while (choice != 20);

    if (bank != nullptr) {
        delete bank;
        bank = nullptr;
    }

    if (customer != nullptr) {
        delete customer;
        customer = nullptr;
    }

    if (account != nullptr) {
        delete account;
        account = nullptr;
    }

    if (transaction != nullptr) {
        delete transaction;
        transaction = nullptr;
    }
}