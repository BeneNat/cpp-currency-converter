#include <iostream>
#include <limits>

#include "CurrencyConverter.h"

// Validation for user input (currency code)
std::string getValidCurrencyCode(const CurrencyConverter& converter, const std::string& order) {
    std::string currencyCode {};
    while (true) {
        std::cout << "Enter " << order << " currency code: ";
        std::cin >> currencyCode;

        if (converter.isValidCurrency(currencyCode)) {
            return currencyCode;
        } else {
            std::cout << "--------------------" << std::endl;
            std::cout << "Invalid currency code. Please try again.\n";
            std::cout << "--------------------" << std::endl;
        }
    }
}

// Validation for user input (amount)
double getValidAmount() {
    double amount {};
    while (true) {
        std::cout << "Enter amount to convert: ";
        std::cin >> amount;

        if (std::cin.fail() || amount <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "--------------------" << std::endl;
            std::cout << "Invalid amount. Please enter a positive number.\n";
            std::cout << "--------------------" << std::endl;
        } else {
            return amount;
        }
    }
}

// Display main menu
void showMainMenu() {
    std::cout << "\n-------- Currency Converter --------\n";
    std::cout << "1. Display available currencies\n";
    std::cout << "2. Convert currency\n";
    std::cout << "3. Add or update currency\n";
    std::cout << "4. Save and Exit\n";
    std::cout << "Please select an option: ";
}

// Main function
int main() {
    try {
        // Create converter object
        CurrencyConverter converter;

        while (true) {
            showMainMenu(); // Display menu
            int choice {};
            std::cin >> choice;     // Take user input

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "--------------------" << std::endl;
                std::cout << "Invalid choice. Please try again.\n";
                std::cout << "--------------------" << std::endl;
                continue;
            }

            switch (choice) {
                case 1: {   // Display available currencies
                    converter.displayRates();
                    break;
                }
                case 2: {   // Convert Currencies
                    converter.displayRates();
                    std::cout << "--------------------" << std::endl;
                    std::string fromCurrency = getValidCurrencyCode(converter, "from");
                    std::string toCurrency = getValidCurrencyCode(converter, "to");
                    double amount = getValidAmount();

                    double convertedAmount = converter.convertCurrency(fromCurrency, toCurrency, amount);
                    std::cout << "--------------------" << std::endl;
                    std::cout << amount << " " << fromCurrency << " = " << convertedAmount << " " << toCurrency << std::endl;
                    break;
                }
                case 3: {   // Add or modify currency
                    std::string currency {};
                    double rate {};
                    std::cout << "--------------------" << std::endl;
                    std::cout << "Enter currency code to add/update: ";
                    std::cin >> currency;
                    std::cout << "Enter conversion rate to PLN: ";
                    std::cin >> rate;

                    if (rate <= 0) {
                        std::cout << "--------------------" << std::endl;
                        std::cout << "Invalid rate. Must be positive number.\n";
                        std::cout << "--------------------" << std::endl;
                        break;
                    }
                    
                    converter.addOrUpdateCurrency(currency, rate);
                    break;
                }
                case 4: {   // Save and Exit
                    std::cout << "--------------------" << std::endl;
                    std::cout << "Saving rates and exiting. Thank you for using!\n";
                    std::cout << "--------------------" << std::endl;
                    converter.saveRatesToFile();
                    return 0;
                }
                default:
                    std::cout << "--------------------" << std::endl;
                    std::cout << "Invalid option. Please try again.\n";
                    std::cout << "--------------------" << std::endl;
            }
        }
    } catch (const std::exception& e){
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}