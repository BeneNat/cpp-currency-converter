#ifndef CURRENCY_CONVERTER_H
#define CURRENCY_CONVERTER_H

#include <iostream>
#include <map>
#include <fstream>
#include <stdexcept>

class CurrencyConverter {
    private:
        // Map storing currency rates (currency code -> rate in relation to PLN)
        std::map<std::string, double> exchangeRates;

        // Function returns default exchanges rates
        static std::map<std::string, double> getDefaultExchangeRates();
    public:
        // Constructor
        // Tries read rates from file if it is not possible load default exchange rates
        CurrencyConverter();

        // Save exchange rates to file
        void saveRatesToFile();

        // Read rates from file
        void loadRatesFromFile();

        // Display available exchange rates
        void displayRates() const;

        // Add or update Currency
        void addOrUpdateCurrency(const std::string& currency, double rate);

        // Converts an amount from one currency to another
        double convertCurrency(const std::string& fromCurrency, const std::string& toCurrency, double amount);

        // Check is currency code is okay
        bool isValidCurrency(const std::string& currency) const;
};

#endif