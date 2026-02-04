#include "CurrencyConverter.h"
#include <fstream>

// Function returns default exchanges rates
std::map<std::string, double> CurrencyConverter::getDefaultExchangeRates() {
    return {
        {"PLN", 1.0},   // base currency
        {"USD", 0.24},  // 1 PLN = 0.24 USD
        {"EUR", 0.23},  // 1 PLN = 0.23 EUR
        {"GBP", 0.2},   // 1 PLN = 0.2 GBP
        {"JPY", 37.66}, // 1 PLN = 37.66 JPY
        {"INR", 20.74}  // 1 PLN = 20.74 INR (Indian Rupee)
    };
}
// Constructor
// Tries read rates from file if it is not possible load default exchange rates
CurrencyConverter::CurrencyConverter() {
try {
    loadRatesFromFile();    // Try load rates from file
} catch (const std::exception& e) {
    std::cerr << "Warning: " << e.what() << std::endl;
    std::cerr << "Creating new file with default rates.\n";
    exchangeRates = getDefaultExchangeRates();  // Set default rates
    saveRatesToFile();  // Save default rates to file
}
}

// Save exchange rates to file
void CurrencyConverter::saveRatesToFile() {
    // Open file in write mode. If data exists in file overwrite it
    std::ofstream file("currency_rates.txt", std::ios::out | std::ios::trunc);

    if (file.is_open()) {
        // Save currency with rate
        for (const auto& pair : exchangeRates) {
            file << pair.first << " " << pair.second << std:: endl;
        }
        file.close();   // Close file
    } else {
        std::cout << "--------------------" << std::endl;
        throw std::runtime_error("Error saving eschange rates to file.");
        std::cout << "--------------------" << std::endl;
    }
}

// Read rates from file
void CurrencyConverter::loadRatesFromFile() {
    // Open file
    std::ifstream file("currency_rates.txt");
    if (file.is_open()) {
        exchangeRates.clear();  // Clear previous values
        std::string currency {};
        double rate {};

        // Load data in currency code and rate
        while (file >> currency >> rate) {
            exchangeRates[currency] = rate;
        }

        // Ff file is empty
        if (exchangeRates.empty()) {
            std::cout << "--------------------" << std::endl;
            throw std::runtime_error("File is empty or has invalid data.");
            std::cout << "--------------------" << std::endl;
        }

        file.close();   // Close file
    } else {
        std::cout << "--------------------" << std::endl;
        throw std::runtime_error("Error opening file 'currency_rates.txt'.");
        std::cout << "--------------------" << std::endl;
    }
}

// Display available exchange rates
void CurrencyConverter::displayRates() const {
    std::cout << "--------------------" << std::endl;
    std::cout << "Available Currencies and Conversion Rates (to PLN): \n";
    // Display currency code and it rate to PLN
    for (const auto& pair : exchangeRates) {
        std::cout << "> "<< pair.first << ": " << pair.second << std::endl;
    }
}

// Add or update Currency
void CurrencyConverter::addOrUpdateCurrency(const std::string& currency, double rate) {
    exchangeRates[currency] = rate;     // Add new or modify existing value
    std::cout << "--------------------" << std::endl;
    std::cout << "Currency " << currency << " updated with rate: " << rate << std::endl;
}

// Converts an amount from one currency to another
double CurrencyConverter::convertCurrency(const std::string& fromCurrency, const std::string& toCurrency, double amount) {
    if (exchangeRates.find(fromCurrency) == exchangeRates.end() || exchangeRates.find(toCurrency) == exchangeRates.end()) {
        std::cout << "--------------------" << std::endl;
        throw std::invalid_argument("Invalid currency code.");
        std::cout << "--------------------" << std::endl;
    }

    double fromRate = exchangeRates[fromCurrency];  // Rate input currency
    double toRate = exchangeRates[toCurrency];      // Rate output currency

    double amountInPLN = amount / fromRate;     // Convert to PLN
    
    return amountInPLN * toRate;        // Convert to target currency
}

// Check is currency code is okay
bool CurrencyConverter::isValidCurrency(const std::string& currency) const {
    return exchangeRates.find(currency) != exchangeRates.end();
}