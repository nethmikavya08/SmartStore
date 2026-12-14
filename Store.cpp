#include "Store.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <limits>
#include <chrono>
#include <ctime>
#include <algorithm>

using namespace std;

Store::Store() { loadData(); }

int Store::findProductIndex(int id) const {
    for (size_t i = 0; i < products.size(); ++i)
        if (products[i].id == id) return static_cast<int>(i);
    return -1;
}

bool Store::readInt(const string& prompt, int& value) {
    cout << prompt;
    if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return true; }
    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid number. Please try again.\n";
    return false;
}

bool Store::readDouble(const string& prompt, double& value) {
    cout << prompt;
    if (cin >> value && value >= 0) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return true; }
    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter a valid non-negative amount.\n";
    return false;
}

string Store::readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

string Store::todayDate() {
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &t);
#else
    localtime_r(&t, &local);
#endif
    ostringstream out;
    out << put_time(&local, "%Y-%m-%d");
    return out.str();
}

void Store::loadData() {
    ifstream pf("products.txt");
    string line;
    while (getline(pf, line)) {
        stringstream ss(line); Product p; string price;
        if (getline(ss, line, '|')) p.id = stoi(line); else continue;
        if (!getline(ss, p.name, '|')) continue;
        if (!getline(ss, p.category, '|')) continue;
        if (!getline(ss, price, '|')) continue;
        if (!getline(ss, line, '|')) continue;
        try { p.price = stod(price); p.quantity = stoi(line); products.push_back(p); }
        catch (...) { /* Ignore damaged records */ }
    }
    ifstream sf("sales.txt");
    while (getline(sf, line)) {
        stringstream ss(line); Sale s; string field;
        try {
            getline(ss, field, '|'); s.saleId = stoi(field);
            getline(ss, field, '|'); s.productId = stoi(field);
            getline(ss, s.productName, '|');
            getline(ss, field, '|'); s.quantity = stoi(field);
            getline(ss, field, '|'); s.unitPrice = stod(field);
            getline(ss, field, '|'); s.total = stod(field);
            getline(ss, s.date, '|');
            sales.push_back(s); nextSaleId = max(nextSaleId, s.saleId + 1);
        } catch (...) { /* Ignore damaged records */ }
    }
}

void Store::addProduct() {
    Product p;
    if (!readInt("Product ID: ", p.id)) return;
    if (p.id <= 0 || findProductIndex(p.id) != -1) { cout << "ID must be positive and unique.\n"; return; }
    p.name = readText("Product name: ");
    p.category = readText("Category: ");
    if (p.name.empty() || p.category.empty()) { cout << "Name and category cannot be empty.\n"; return; }
    if (!readDouble("Unit price (Rs.): ", p.price)) return;
    if (!readInt("Opening quantity: ", p.quantity) || p.quantity < 0) { cout << "Quantity cannot be negative.\n"; return; }
    products.push_back(p); saveData(); cout << "Product added successfully.\n";
}

void Store::viewProducts() const {
    if (products.empty()) { cout << "No products found.\n"; return; }
    cout << "\n" << left << setw(8) << "ID" << setw(24) << "PRODUCT" << setw(18) << "CATEGORY" << right << setw(12) << "PRICE" << setw(10) << "QTY" << "\n";
    cout << string(72, '-') << "\n";
    for (const auto& p : products)
        cout << left << setw(8) << p.id << setw(24) << p.name.substr(0, 22) << setw(18) << p.category.substr(0, 16)
             << right << setw(12) << fixed << setprecision(2) << p.price << setw(10) << p.quantity << "\n";
}

void Store::searchProduct() const {
    int id; if (!readInt("Enter product ID: ", id)) return;
    int i = findProductIndex(id);
    if (i == -1) { cout << "Product not found.\n"; return; }
    const auto& p = products[i];
    cout << "Name: " << p.name << "\nCategory: " << p.category << "\nPrice: Rs. " << fixed << setprecision(2) << p.price << "\nQuantity: " << p.quantity << "\n";
}

void Store::updateProduct() {
    int id; if (!readInt("Enter product ID to update: ", id)) return;
    int i = findProductIndex(id);
    if (i == -1) { cout << "Product not found.\n"; return; }
    Product& p = products[i];
    cout << "Press Enter to keep the current name/category.\n";
    string value = readText("New name [" + p.name + "]: "); if (!value.empty()) p.name = value;
    value = readText("New category [" + p.category + "]: "); if (!value.empty()) p.category = value;
    cout << "Current price: Rs. " << p.price << "\n";
    if (!readDouble("New price: ", p.price)) return;
    if (!readInt("New quantity: ", p.quantity) || p.quantity < 0) { cout << "Quantity cannot be negative.\n"; return; }
    saveData(); cout << "Product updated.\n";
}

void Store::deleteProduct() {
    int id; if (!readInt("Enter product ID to delete: ", id)) return;
    int i = findProductIndex(id);
    if (i == -1) { cout << "Product not found.\n"; return; }
    string confirm = readText("Delete " + products[i].name + "? (yes/no): ");
    if (confirm == "yes" || confirm == "YES") { products.erase(products.begin() + i); saveData(); cout << "Product deleted.\n"; }
    else cout << "Delete cancelled.\n";
}

void Store::recordSale() {
    int id, qty; if (!readInt("Product ID: ", id)) return;
    int i = findProductIndex(id);
    if (i == -1) { cout << "Product not found.\n"; return; }
    if (!readInt("Quantity to sell: ", qty) || qty <= 0) { cout << "Quantity must be greater than zero.\n"; return; }
    Product& p = products[i];
    if (qty > p.quantity) { cout << "Not enough stock. Available: " << p.quantity << "\n"; return; }
    Sale s; s.saleId = nextSaleId++; s.productId = p.id; s.productName = p.name;
    s.quantity = qty; s.unitPrice = p.price; s.total = qty * p.price; s.date = todayDate();
    p.quantity -= qty; sales.push_back(s); saveData();
    cout << "Sale recorded successfully.\nAmount: Rs. " << fixed << setprecision(2) << s.total << "\nRemaining stock: " << p.quantity << "\n";
}

void Store::viewSales() const {
    if (sales.empty()) { cout << "No sales recorded.\n"; return; }
    cout << "\n" << left << setw(9) << "SALE ID" << setw(13) << "DATE" << setw(23) << "PRODUCT" << right << setw(8) << "QTY" << setw(13) << "TOTAL (Rs.)" << "\n";
    cout << string(66, '-') << "\n";
    for (const auto& s : sales)
        cout << left << setw(9) << s.saleId << setw(13) << s.date << setw(23) << s.productName.substr(0, 21)
             << right << setw(8) << s.quantity << setw(13) << fixed << setprecision(2) << s.total << "\n";
}

void Store::showDashboard() const {
    int units = 0, low = 0; double stockValue = 0, revenue = 0;
    for (const auto& p : products) { units += p.quantity; stockValue += p.price * p.quantity; if (p.quantity <= 5) ++low; }
    for (const auto& s : sales) revenue += s.total;
    cout << "\n========== BUSINESS DASHBOARD ==========\n";
    cout << "Total product types : " << products.size() << "\n";
    cout << "Units in stock      : " << units << "\n";
    cout << "Current stock value : Rs. " << fixed << setprecision(2) << stockValue << "\n";
    cout << "Total sales revenue : Rs. " << revenue << "\n";
    cout << "Number of sales     : " << sales.size() << "\n";
    cout << "Low-stock products  : " << low << "\n";
    cout << "========================================\n";
}

void Store::lowStockReport() const {
    bool found = false;
    cout << "\nLOW-STOCK REPORT (5 or fewer items)\n";
    for (const auto& p : products) if (p.quantity <= 5) {
        cout << "ID: " << p.id << " | " << p.name << " | Remaining: " << p.quantity << "\n"; found = true;
    }
    if (!found) cout << "All products have sufficient stock.\n";
}

void Store::saveData() const {
    ofstream pf("products.txt", ios::trunc);
    for (const auto& p : products) pf << p.id << '|' << p.name << '|' << p.category << '|' << p.price << '|' << p.quantity << '\n';
    ofstream sf("sales.txt", ios::trunc);
    for (const auto& s : sales) sf << s.saleId << '|' << s.productId << '|' << s.productName << '|' << s.quantity << '|' << s.unitPrice << '|' << s.total << '|' << s.date << '\n';
}
