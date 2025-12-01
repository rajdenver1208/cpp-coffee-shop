#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

struct Item {
std::string name;
double price; // in Philippine Peso
int quantity;
};

class CoffeePastryShop {
private:
std::vector<Item> inventory;

public:
CoffeePastryShop() {
// Initialize inventory
inventory.push_back({"Cappuccino", 180, 10});
inventory.push_back({"Latte", 160, 8});
inventory.push_back({"Mocha", 200, 5});
inventory.push_back({"Americano", 150, 12});
inventory.push_back({"Cheese Croissant", 60, 15});
inventory.push_back({"Chocolate Muffin", 55, 10});
inventory.push_back({"Blueberry Danish", 70, 8});
}

void showMenu() {
    std::cout << "\n==== Coffee & Pastry Menu ====\n";
    std::cout << std::left << std::setw(5) << "No"
              << std::setw(20) << "Item"
              << std::setw(10) << "Price (₱)"
              << "Quantity\n";
    for (size_t i = 0; i < inventory.size(); ++i) {
        std::cout << std::setw(5) << i+1
                  << std::setw(20) << inventory[i].name
                  << std::setw(10) << inventory[i].price
                  << inventory[i].quantity << "\n";
    }
}

void takeOrder() {
    int choice, orderQty;
    double total = 0.0;

    while (true) {
        showMenu();
        std::cout << "\nEnter item number to order (0 to finish): ";
        std::cin >> choice;

        if (choice == 0) break;
        if (choice < 1 || choice > (int)inventory.size()) {
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        std::cout << "Enter quantity: ";
        std::cin >> orderQty;

        if (orderQty > inventory[choice-1].quantity) {
            std::cout << "Not enough stock. Available: " << inventory[choice-1].quantity << "\n";
            continue;
        }

        inventory[choice-1].quantity -= orderQty;
        double itemTotal = inventory[choice-1].price * orderQty;
        total += itemTotal;

        std::cout << orderQty << " x " << inventory[choice-1].name 
                  << " added to order. Item total: ₱" << itemTotal << "\n";
    }

    std::cout << "\n=== Order Summary ===\n";
    std::cout << "Total amount due: ₱" << total << "\n";
}

};

int main() {
CoffeePastryShop shop;
std::cout << "Welcome to the Virtual Coffee & Pastry Shop!\n";

char choice;
do {
    shop.takeOrder();
    std::cout << "Do you want to place another order? (y/n): ";
    std::cin >> choice;
} while (choice == 'y' || choice == 'Y');

std::cout << "Thank you for visiting! Have a nice day.\n";
return 0;

}