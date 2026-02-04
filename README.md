# Currency Converter - Console Application

This repository contains the source code and documentation for the **Currency Converter** console application. The project was designed and implemented as the final coursework for the **Object-Oriented Programming Languages** course at AGH University of Krakow.

## Project Description

The primary objective of this project is to demonstrate the practical application of Object-Oriented Programming (OOP) principles in C++, including encapsulation, file I/O operations, and usage of the Standard Template Library (STL). The application provides a robust tool for real-time currency conversion and exchange rate management with data persistence.

The codebase covers:
* **Core Logic:** Implementation of the `CurrencyConverter` class managing exchange rates relative to a base currency (PLN).
* **Data Persistence:** Automatic loading and saving of exchange rates from/to a local text file (`currency_rates.txt`) using `std::fstream`.
* **STL Integration:** Utilization of `std::map` for efficient O(log n) storage and retrieval of currency codes and rates.
* **Error Handling:** Robust input validation and exception handling (`std::invalid_argument`) for safe user interaction.
* **Interactive Interface:** A text-based menu system allowing users to view rates, perform conversions, and update the database dynamically.

## Repository Structure

The repository is organized to separate the source code from data and documentation:

* **`src/`**: Contains the main application source code implemented in C++.
    * **`main.cpp`**: Application entry point. Handles the main loop, menu display, and user input validation (`getValidCurrencyCode`, `getValidAmount`).
    * **`CurrencyConverter.h`**: Header file defining the class interface, member variables, and methods.
    * **`CurrencyConverter.cpp`**: Implementation of business logic, including conversion formulas and file operations (`loadRatesFromFile`, `saveRatesToFile`).

* **`data/`**:
    * `currency_rates.txt`: The flat-file database storing exchange rates in `CODE RATE` format (e.g., `USD 0.24`).

* **`docs/`**: Project documentation.
    * `CurrencyConverter_Documentation.pdf`: Detailed project report describing features, architecture, and user manual.

## Dependencies

The project is built using standard C++ libraries and requires no external dependencies.

* **Language Standard:** C++17 (or newer recommended).
* **Standard Libraries:**
    * `<iostream>`, `<string>`: I/O and text manipulation.
    * `<map>`: Dictionary structure for rates.
    * `<fstream>`: File reading and writing.
    * `<limits>`, `<stdexcept>`: Input validation and error handling.

## Usage Instructions

To run the application on your local machine, follow these steps:

1. **Clone the repository:**
    ```bash
    git clone [https://github.com/BeneNat/cpp-currency-converter.git](https://github.com/BeneNat/cpp-currency-converter.git)
    cd cpp-currency-converter
    ```

2. **Build the Project:**
   Navigate to the `src` directory and compile the source files using `g++` (or your preferred C++ compiler).
    ```bash
    cd src
    g++ main.cpp CurrencyConverter.cpp -o currency_app
    ```

3. **Run the Application:**
   Execute the compiled binary.
   *Note: Ensure `currency_rates.txt` is in the same directory as the executable, or the program will create a new one with default values.*
    ```bash
    ./currency_app
    ```
   *(On Windows, run `currency_app.exe`)*

## Author and Context

* **Author:** Filip Żurek
* **Institution:** AGH University of Krakow
* **Faculty:** Faculty of Computer Science, Electronics and Telecommunications
* **Field of Study:** Electronics and Telecommunications
* **Course:** Object-Oriented Programming Languages

## License
This software is distributed under the MIT License. Refer to the [LICENSE](LICENSE) file for the full text.

---
AGH University of Krakow - Object-Oriented Programming Languages Project 2025