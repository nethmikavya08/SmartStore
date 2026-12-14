#ifndef STORE_H
#define STORE_H

#include <string>
#include <vector>

struct Product {
    int id{};
    std::string name;
    std::string category;
    double price{};
    int quantity{};
};

struct Sale {
    int saleId{};
    int productId{};
    std::string productName;
    int quantity{};
    double unitPrice{};
    double total{};
    std::string date;
};

class Store {
private:
    std::vector<Product> products;
    std::vector<Sale> sales;
    int nextSaleId = 1;
    void loadData();
    int findProductIndex(int id) const;
    static bool readInt(const std::string& prompt, int& value);
    static bool readDouble(const std::string& prompt, double& value);
    static std::string readText(const std::string& prompt);
    static std::string todayDate();
public:
    Store();
    void addProduct();
    void viewProducts() const;
    void searchProduct() const;
    void updateProduct();
    void deleteProduct();
    void recordSale();
    void viewSales() const;
    void showDashboard() const;
    void lowStockReport() const;
    void saveData() const;
};

#endif
