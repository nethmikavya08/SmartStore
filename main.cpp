#include <iostream>
#include <iomanip>
#include <limits>
#include "Store.h"

using namespace std;

int main() {
    Store store;
    int choice;
    do {
        cout << "\n============================================\n";
        cout << "       SMARTSTORE - INVENTORY & SALES       \n";
        cout << "============================================\n";
        cout << "1. Add product\n";
        cout << "2. View all products\n";
        cout << "3. Search product\n";
        cout << "4. Update product\n";
        cout << "5. Delete product\n";
        cout << "6. Record a sale\n";
        cout << "7. View sales history\n";
        cout << "8. Business dashboard\n";
        cout << "9. Low-stock report\n";
        cout << "0. Save and exit\n";
        cout << "--------------------------------------------\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: store.addProduct(); break;
            case 2: store.viewProducts(); break;
            case 3: store.searchProduct(); break;
            case 4: store.updateProduct(); break;
            case 5: store.deleteProduct(); break;
            case 6: store.recordSale(); break;
            case 7: store.viewSales(); break;
            case 8: store.showDashboard(); break;
            case 9: store.lowStockReport(); break;
            case 0: store.saveData(); cout << "Data saved. Thank you for using SmartStore!\n"; break;
            default: cout << "Please select a valid option.\n";
        }
    } while (choice != 0);
    return 0;
}
