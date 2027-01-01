// ============================================================
//       AUTOMATED VEHICLE PRESCRIPTION SYSTEM
// ============================================================
// Project By  : Agastya Singh Rawat (251030214)
//               Arnav Singh (251030197)
//               Neerav Katoch (251030212)
// Batch       : 25BT03
// Language    : C++
// Description : A system that recommends the most suitable
//               car to users by analyzing their preferences,
//               budget, and requirements using decision logic
//
// Contributions:
//   Neerav  - System flow design and decision-making logic
//   Agastya - Core C++ functionalities, conditional
//             statements, functions, and data handling
//   Arnav   - User interface, testing, output clarity
//
// Compile: g++ -std=c++17 -o VehiclePrescription main.cpp
// Run:     ./VehiclePrescription
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cctype>
#include <cmath>
#include <cstdlib>
using namespace std;

// ============================================================
// SECTION 1 - CUSTOM EXCEPTION CLASSES
// ============================================================

// Exception for invalid user input
class InvalidInputException : public exception {
    string message;
public:
    InvalidInputException(string msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Exception when no cars are found
class NoCarsFoundException : public exception {
public:
    const char* what() const noexcept override {
        return "No cars found matching your preferences!";
    }
};

// Exception for invalid budget
class InvalidBudgetException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid budget! Maximum must be greater than minimum.";
    }
};

// ============================================================
// SECTION 2 - ABSTRACT BASE CLASS : Car
// Neerav - Decision-making logic and system flow
// ============================================================

class Car {
protected:
    string brand;
    string model;
    string fuelType;
    string category;
    string usageType;
    string transmission;
    double price;
    double mileage;
    int seatingCapacity;
    int year;

public:
    // Constructor with initializer list
    Car(string br, string mo, string fuel, string cat,
        string usage, string trans, double pr,
        double mil, int seats, int yr)
        : brand(br), model(mo), fuelType(fuel), category(cat),
          usageType(usage), transmission(trans), price(pr),
          mileage(mil), seatingCapacity(seats), year(yr) {}

    // Virtual destructor
    virtual ~Car() {}

    // Pure virtual functions - must be implemented by derived classes
    virtual void displayDetails() const = 0;
    virtual string getDescription() const = 0;
    virtual double getComfortScore() const = 0;
    virtual double getEfficiencyScore() const = 0;

    // Getters
    string getBrand()        const { return brand; }
    string getModel()        const { return model; }
    string getFuelType()     const { return fuelType; }
    string getCategory()     const { return category; }
    string getUsageType()    const { return usageType; }
    string getTransmission() const { return transmission; }
    double getPrice()        const { return price; }
    double getMileage()      const { return mileage; }
    int getSeats()           const { return seatingCapacity; }
    int getYear()            const { return year; }

    // Electric cars use no fuel, so km/l does not apply to them
    bool isElectric() const { return fuelType == "Electric"; }

    string getMileageText() const {
        if (isElectric()) return "N/A (electric)";
        ostringstream text;
        text << mileage << " km/l";
        return text.str();
    }

    // --------------------------------------------------------
    // Function Overloading - same name, different parameters
    // --------------------------------------------------------

    // Version 1 - show full details
    void showInfo() const {
        cout << "  Brand        : " << brand << endl;
        cout << "  Model        : " << model << endl;
        cout << "  Year         : " << year << endl;
        cout << "  Category     : " << category << endl;
        cout << "  Fuel Type    : " << fuelType << endl;
        cout << "  Price        : Rs. " << price << " Lakhs" << endl;
        cout << "  Mileage      : " << getMileageText() << endl;
        cout << "  Seating      : " << seatingCapacity << " persons" << endl;
        cout << "  Usage        : " << usageType << endl;
        cout << "  Transmission : " << transmission << endl;
    }

    // Version 2 - show short one line info (bool parameter)
    void showInfo(bool shortForm) const {
        if (shortForm) {
            cout << "  " << brand << " " << model
                 << " | Rs." << price << "L"
                 << " | " << fuelType
                 << " | " << category << endl;
        } else {
            showInfo();
        }
    }

    // Version 3 - show info with a heading label (string parameter)
    void showInfo(string label) const {
        cout << "\n  [" << label << "]" << endl;
        cout << "  " << brand << " " << model << " (" << year << ")" << endl;
        cout << "  Price   : Rs. " << price << " Lakhs" << endl;
        cout << "  Fuel    : " << fuelType << endl;
        cout << "  Mileage : " << getMileageText() << endl;
    }

    // --------------------------------------------------------
    // Operator Overloading
    // --------------------------------------------------------

    // < operator - compare by price
    bool operator<(const Car& other) const {
        return this->price < other.price;
    }

    // > operator - compare by price
    bool operator>(const Car& other) const {
        return this->price > other.price;
    }

    // == operator - check if same car
    bool operator==(const Car& other) const {
        return (this->brand == other.brand &&
                this->model == other.model);
    }

    // << operator - print car using cout
    friend ostream& operator<<(ostream& os, const Car& c) {
        os << c.brand << " " << c.model
           << " | Rs." << c.price << "L"
           << " | " << c.fuelType
           << " | " << c.getMileageText();
        return os;
    }
};

// ============================================================
// SECTION 3 - DERIVED CLASSES
// Agastya - Core C++ functionalities and data handling
// ============================================================

// Derived Class 1 - Hatchback
class Hatchback : public Car {
private:
    bool hasSunroof;
    string safetyRating;

public:
    Hatchback(string br, string mo, string fuel,
              string usage, string trans, double pr,
              double mil, int seats, int yr,
              bool sunroof, string safety)
        : Car(br, mo, fuel, "Hatchback", usage, trans,
              pr, mil, seats, yr),
          hasSunroof(sunroof), safetyRating(safety) {}

    void displayDetails() const override {
        cout << "\n  ------- HATCHBACK -------" << endl;
        showInfo();
        cout << "  Sunroof      : " << (hasSunroof ? "Yes" : "No") << endl;
        cout << "  Safety Rating: " << safetyRating << endl;
        cout << "  About        : " << getDescription() << endl;
    }

    string getDescription() const override {
        return "Small, fuel efficient car best for city driving.";
    }

    double getComfortScore() const override {
        double score = 5.0;
        if (hasSunroof) score += 1.0;
        if (transmission == "Automatic") score += 0.5;
        if (safetyRating == "5-Star") score += 1.5;
        else if (safetyRating == "4-Star") score += 1.0;
        else if (safetyRating == "3-Star") score += 0.5;
        return score;
    }

    double getEfficiencyScore() const override {
        if (isElectric()) return 10.0;
        if (mileage >= 22) return 10.0;
        else if (mileage >= 18) return 8.0;
        else if (mileage >= 14) return 6.0;
        else return 4.0;
    }
};

// Derived Class 2 - Sedan
class Sedan : public Car {
private:
    string interiorQuality;
    bool hasADAS;

public:
    Sedan(string br, string mo, string fuel,
          string usage, string trans, double pr,
          double mil, int seats, int yr,
          string interior, bool adas)
        : Car(br, mo, fuel, "Sedan", usage, trans,
              pr, mil, seats, yr),
          interiorQuality(interior), hasADAS(adas) {}

    void displayDetails() const override {
        cout << "\n  ------- SEDAN -------" << endl;
        showInfo();
        cout << "  Interior     : " << interiorQuality << endl;
        cout << "  ADAS         : " << (hasADAS ? "Yes" : "No") << endl;
        cout << "  About        : " << getDescription() << endl;
    }

    string getDescription() const override {
        return "Stylish and comfortable car for families and professionals.";
    }

    double getComfortScore() const override {
        double score = 6.5;
        if (interiorQuality == "Premium") score += 2.0;
        else if (interiorQuality == "Standard") score += 1.0;
        if (hasADAS) score += 1.0;
        if (transmission == "Automatic") score += 0.5;
        return score;
    }

    double getEfficiencyScore() const override {
        if (isElectric()) return 10.0;
        if (mileage >= 20) return 9.0;
        else if (mileage >= 15) return 7.0;
        else if (mileage >= 10) return 5.0;
        else return 3.0;
    }
};

// Derived Class 3 - SUV
class SUV : public Car {
private:
    bool is4WD;
    int groundClearance;

public:
    SUV(string br, string mo, string fuel,
        string usage, string trans, double pr,
        double mil, int seats, int yr,
        bool fourWD, int gClear)
        : Car(br, mo, fuel, "SUV", usage, trans,
              pr, mil, seats, yr),
          is4WD(fourWD), groundClearance(gClear) {}

    void displayDetails() const override {
        cout << "\n  ------- SUV -------" << endl;
        showInfo();
        cout << "  4WD          : " << (is4WD ? "Yes" : "No") << endl;
        cout << "  Ground Clear : " << groundClearance << " mm" << endl;
        cout << "  About        : " << getDescription() << endl;
    }

    string getDescription() const override {
        return "Powerful and spacious car for highways and rough terrain.";
    }

    double getComfortScore() const override {
        double score = 6.0;
        if (is4WD) score += 2.0;
        if (groundClearance >= 200) score += 1.0;
        if (seatingCapacity >= 7) score += 0.5;
        if (transmission == "Automatic") score += 0.5;
        return score;
    }

    double getEfficiencyScore() const override {
        if (isElectric()) return 10.0;
        if (mileage >= 18) return 8.0;
        else if (mileage >= 14) return 6.0;
        else if (mileage >= 10) return 4.0;
        else return 2.0;
    }
};

// Derived Class 4 - MUV
class MUV : public Car {
private:
    int bootSpace;
    bool hasSliderDoors;

public:
    MUV(string br, string mo, string fuel,
        string usage, string trans, double pr,
        double mil, int seats, int yr,
        int boot, bool slider)
        : Car(br, mo, fuel, "MUV", usage, trans,
              pr, mil, seats, yr),
          bootSpace(boot), hasSliderDoors(slider) {}

    void displayDetails() const override {
        cout << "\n  ------- MUV -------" << endl;
        showInfo();
        cout << "  Boot Space   : " << bootSpace << " litres" << endl;
        cout << "  Slider Doors : " << (hasSliderDoors ? "Yes" : "No") << endl;
        cout << "  About        : " << getDescription() << endl;
    }

    string getDescription() const override {
        return "High capacity car great for large families and long trips.";
    }

    double getComfortScore() const override {
        double score = 5.5;
        if (bootSpace >= 300) score += 1.5;
        if (hasSliderDoors) score += 1.0;
        if (seatingCapacity >= 7) score += 1.0;
        if (transmission == "Automatic") score += 0.5;
        return score;
    }

    double getEfficiencyScore() const override {
        if (isElectric()) return 10.0;
        if (mileage >= 18) return 8.0;
        else if (mileage >= 14) return 6.0;
        else if (mileage >= 10) return 4.0;
        else return 2.5;
    }
};

// ============================================================
// SECTION 4 - TEMPLATE FUNCTIONS
// Agastya - Generic data handling functions
// ============================================================

// Template to find minimum value
template <typename T>
T findMin(vector<T> values) {
    T minVal = values[0];
    for (int i = 1; i < values.size(); i++) {
        if (values[i] < minVal)
            minVal = values[i];
    }
    return minVal;
}

// Template to find maximum value
template <typename T>
T findMax(vector<T> values) {
    T maxVal = values[0];
    for (int i = 1; i < values.size(); i++) {
        if (values[i] > maxVal)
            maxVal = values[i];
    }
    return maxVal;
}

// Template to calculate average
template <typename T>
double findAverage(vector<T> values) {
    double sum = 0;
    for (int i = 0; i < values.size(); i++) {
        sum += values[i];
    }
    return sum / values.size();
}

// ============================================================
// SECTION 5 - UI HELPER FUNCTIONS
// Arnav - User interface and output clarity
// ============================================================

void printLine(char ch = '=', int len = 55) {
    cout << string(len, ch) << endl;
}

void printTitle(string title) {
    printLine();
    int space = (55 - title.size()) / 2;
    cout << string(space, ' ') << title << endl;
    printLine();
}

void printSmallTitle(string title) {
    printLine('-', 55);
    cout << "  " << title << endl;
    printLine('-', 55);
}

// Put number formatting back to normal, so one decimal place
// used for scores does not also round the prices printed later
void resetNumberFormat() {
    cout << defaultfloat << setprecision(6);
}

void showMatchBar(double score) {
    int filled = (int)(score * 2);
    cout << "  Match  : [";
    for (int i = 0; i < 20; i++) {
        if (i < filled) cout << "#";
        else cout << "-";
    }
    cout << "] " << fixed << setprecision(1) << score << "/10" << endl;
    resetNumberFormat();
}

// Read one full line of input without spaces at the ends.
// Closes the program if there is no more input to read.
string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\n  No more input. Closing program." << endl;
        exit(0);
    }
    size_t start = line.find_first_not_of(" \t\r");
    if (start == string::npos) return "";
    size_t end = line.find_last_not_of(" \t\r");
    return line.substr(start, end - start + 1);
}

string toLower(string text) {
    for (char& ch : text) ch = tolower((unsigned char)ch);
    return text;
}

// Find the option the user typed, ignoring capital letters.
// Returns an empty string if it is not one of the options.
string matchOption(string input, vector<string> options) {
    for (string option : options) {
        if (toLower(input) == toLower(option)) return option;
    }
    return "";
}

// Convert text to a number. Rejects text like "5abc".
double readNumber() {
    string text = readLine();
    size_t used = 0;
    double value = stod(text, &used);
    if (used != text.size() || !isfinite(value))
        throw InvalidInputException("Enter a valid number.");
    return value;
}

void pauseAndReturn() {
    cout << "\n  Press Enter to go back to main menu...";
    readLine();
}

// ============================================================
// SECTION 6 - CAR DATABASE
// Agastya - Data handling and file handling
// ============================================================

class CarDatabase {
private:
    vector<Car*> cars;
    string fileName;

    // Save car data to file
    void saveToFile() {
        ofstream file(fileName);
        if (!file.is_open()) {
            cout << "  Warning: Could not save to file." << endl;
            return;
        }
        for (Car* c : cars) {
            file << c->getCategory() << "|"
                 << c->getBrand() << "|"
                 << c->getModel() << "|"
                 << c->getFuelType() << "|"
                 << c->getPrice() << "|"
                 << c->getMileage() << "|"
                 << c->getSeats() << "|"
                 << c->getUsageType() << "|"
                 << c->getTransmission() << "|"
                 << c->getYear() << "\n";
        }
        file.close();
    }

public:
    CarDatabase(string file = "car_data.txt") : fileName(file) {}

    ~CarDatabase() {
        for (Car* c : cars) delete c;
    }

    // Load all car data
    void loadCars() {

        // --- HATCHBACKS ---
        cars.push_back(new Hatchback("Maruti", "Swift", "Petrol",
            "City", "Manual", 6.49, 23.2, 5, 2023, false, "4-Star"));

        cars.push_back(new Hatchback("Tata", "Tiago", "Petrol",
            "City", "Manual", 5.60, 19.8, 5, 2023, false, "5-Star"));

        cars.push_back(new Hatchback("Hyundai", "i20", "Petrol",
            "City", "Manual", 7.04, 20.4, 5, 2023, true, "3-Star"));

        cars.push_back(new Hatchback("Maruti", "Baleno", "Petrol",
            "City", "Automatic", 6.61, 22.4, 5, 2023, true, "4-Star"));

        cars.push_back(new Hatchback("Tata", "Altroz", "Petrol",
            "City", "Manual", 6.60, 19.4, 5, 2023, false, "5-Star"));

        cars.push_back(new Hatchback("Renault", "Kwid", "Petrol",
            "City", "Manual", 4.50, 22.3, 5, 2023, false, "0-Star"));

        cars.push_back(new Hatchback("Maruti", "WagonR", "CNG",
            "City", "Manual", 6.10, 34.1, 5, 2023, false, "3-Star"));

        cars.push_back(new Hatchback("Hyundai", "Grand i10", "Petrol",
            "City", "Manual", 6.00, 20.7, 5, 2023, false, "3-Star"));

        // --- SEDANS ---
        cars.push_back(new Sedan("Maruti", "Dzire", "Petrol",
            "Family", "Manual", 6.51, 23.3, 5, 2023, "Standard", false));

        cars.push_back(new Sedan("Honda", "City", "Petrol",
            "Family", "Manual", 11.49, 17.8, 5, 2023, "Standard", false));

        cars.push_back(new Sedan("Hyundai", "Verna", "Petrol",
            "Family", "Automatic", 10.90, 18.6, 5, 2023, "Premium", true));

        cars.push_back(new Sedan("Skoda", "Slavia", "Petrol",
            "Family", "Automatic", 11.49, 19.4, 5, 2023, "Premium", true));

        cars.push_back(new Sedan("Maruti", "Ciaz", "Petrol",
            "Family", "Manual", 9.28, 20.3, 5, 2022, "Standard", false));

        cars.push_back(new Sedan("Honda", "City", "Diesel",
            "Family", "Manual", 13.99, 24.1, 5, 2023, "Standard", false));

        cars.push_back(new Sedan("Toyota", "Yaris", "Petrol",
            "Family", "Automatic", 9.22, 17.1, 5, 2022, "Standard", false));

        // --- SUVs ---
        cars.push_back(new SUV("Tata", "Nexon", "Petrol",
            "Adventure", "Manual", 8.00, 17.4, 5, 2023, false, 209));

        cars.push_back(new SUV("Hyundai", "Creta", "Petrol",
            "Highway", "Automatic", 11.00, 16.8, 5, 2023, false, 190));

        cars.push_back(new SUV("Maruti", "Brezza", "Petrol",
            "City", "Manual", 8.34, 19.8, 5, 2023, false, 195));

        cars.push_back(new SUV("Kia", "Seltos", "Petrol",
            "Highway", "Automatic", 10.90, 16.5, 5, 2023, false, 190));

        cars.push_back(new SUV("Mahindra", "Scorpio-N", "Diesel",
            "Adventure", "Manual", 13.96, 15.2, 7, 2023, true, 200));

        cars.push_back(new SUV("Mahindra", "XUV700", "Diesel",
            "Highway", "Automatic", 14.00, 16.0, 7, 2023, true, 200));

        cars.push_back(new SUV("Hyundai", "Venue", "Petrol",
            "City", "Manual", 7.53, 17.5, 5, 2023, false, 195));

        cars.push_back(new SUV("Tata", "Nexon", "Electric",
            "City", "Automatic", 14.49, 0.0, 5, 2023, false, 209));

        // --- MUVs ---
        cars.push_back(new MUV("Maruti", "Ertiga", "Petrol",
            "Family", "Manual", 8.69, 20.3, 7, 2023, 209, false));

        cars.push_back(new MUV("Toyota", "Innova Crysta", "Diesel",
            "Family", "Manual", 19.77, 15.1, 7, 2023, 300, false));

        cars.push_back(new MUV("Kia", "Carens", "Petrol",
            "Family", "Automatic", 10.00, 16.5, 7, 2023, 216, true));

        cars.push_back(new MUV("Renault", "Triber", "Petrol",
            "Family", "Manual", 6.00, 18.9, 7, 2023, 84, false));

        cars.push_back(new MUV("Maruti", "XL6", "Petrol",
            "Family", "Manual", 11.61, 20.3, 6, 2023, 209, false));

        saveToFile();
        cout << "  Database loaded with "
             << cars.size() << " cars." << endl;
    }

    vector<Car*>& getCars() { return cars; }
    int getTotal() { return cars.size(); }
};

// ============================================================
// SECTION 7 - RECOMMENDATION ENGINE
// Neerav - Decision-making and scoring logic
// ============================================================

class RecommendationEngine {
private:

    // Calculate match score for a car
    double calculateScore(Car* car, double minBudget, double maxBudget,
                          string fuel, string category,
                          string usage, string transmission, int seats) {
        double score = 0;

        // Check budget - if out of budget disqualify
        if (car->getPrice() < minBudget || car->getPrice() > maxBudget) {
            return -1;
        }
        score += 30;

        // Check fuel type
        if (fuel == "Any" || car->getFuelType() == fuel) {
            score += 20;
        }

        // Check category
        if (category == "Any" || car->getCategory() == category) {
            score += 20;
        }

        // Check usage type
        if (usage == "Any" || car->getUsageType() == usage) {
            score += 15;
        }

        // Check transmission
        if (transmission == "Any" || car->getTransmission() == transmission) {
            score += 10;
        }

        // Check seating
        if (car->getSeats() >= seats) {
            score += 5;
        }

        // Add comfort and efficiency bonus
        score += car->getComfortScore() * 0.5;
        score += car->getEfficiencyScore() * 0.5;

        return score;
    }

public:

    // Show top recommended cars
    void showRecommendations(vector<Car*>& cars,
                             double minBudget, double maxBudget,
                             string fuel, string category,
                             string usage, string transmission,
                             int seats, int topN = 5) {

        // Store scores
        vector<pair<double, Car*>> scored;

        for (Car* car : cars) {
            double s = calculateScore(car, minBudget, maxBudget,
                                      fuel, category, usage,
                                      transmission, seats);
            if (s >= 0) {
                scored.push_back({s, car});
            }
        }

        // Check if any cars found
        if (scored.empty()) {
            throw NoCarsFoundException();
        }

        // Sort by score - highest first
        for (int i = 0; i < scored.size(); i++) {
            for (int j = i + 1; j < scored.size(); j++) {
                if (scored[j].first > scored[i].first) {
                    swap(scored[i], scored[j]);
                }
            }
        }

        // Show top N cars
        int count = min(topN, (int)scored.size());
        printTitle("TOP " + to_string(count) + " CARS FOR YOU");

        for (int i = 0; i < count; i++) {
            cout << "\n  Recommendation #" << i + 1 << endl;
            scored[i].second->displayDetails();
            // Highest possible score is 110: 100 for preferences
            // plus up to 5 each for comfort and efficiency
            double barScore = min(10.0, scored[i].first / 11.0);
            showMatchBar(barScore);
        }
    }

    // Show budget summary
    void showBudgetSummary(vector<Car*>& cars,
                           double minBudget, double maxBudget) {
        int within = 0, above = 0;
        for (Car* c : cars) {
            if (c->getPrice() >= minBudget &&
                c->getPrice() <= maxBudget) within++;
            else above++;
        }
        cout << "  Cars within your budget : " << within << endl;
        cout << "  Cars outside budget     : " << above << endl;
    }

    // Compare two cars side by side
    void compareTwoCars(vector<Car*>& cars,
                        string name1, string name2) {
        name1 = toLower(name1);
        name2 = toLower(name2);
        if (name1.empty() || name2.empty()) {
            throw InvalidInputException("Please enter both car names.");
        }

        Car* c1 = nullptr;
        Car* c2 = nullptr;

        for (Car* c : cars) {
            // Fuel is included so "Nexon Electric" can be found too
            string full = toLower(c->getBrand() + " " + c->getModel()
                                  + " " + c->getFuelType());
            if (full.find(name1) != string::npos && c1 == nullptr)
                c1 = c;
            if (full.find(name2) != string::npos && c2 == nullptr)
                c2 = c;
        }

        if (!c1 || !c2) {
            throw InvalidInputException(
                "One or both cars not found. Check spelling.");
        }
        if (c1 == c2) {
            throw InvalidInputException(
                "Both names match the same car. Enter two different cars.");
        }

        printTitle("CAR COMPARISON");
        cout << left
             << setw(20) << "Feature"
             << setw(22) << (c1->getBrand()+" "+c1->getModel())
             << setw(22) << (c2->getBrand()+" "+c2->getModel())
             << endl;
        printLine('-', 55);
        cout << setw(20) << "Category"
             << setw(22) << c1->getCategory()
             << setw(22) << c2->getCategory() << endl;
        cout << setw(20) << "Price (Lakhs)"
             << setw(22) << c1->getPrice()
             << setw(22) << c2->getPrice() << endl;
        cout << setw(20) << "Fuel"
             << setw(22) << c1->getFuelType()
             << setw(22) << c2->getFuelType() << endl;
        cout << setw(20) << "Mileage"
             << setw(22) << c1->getMileageText()
             << setw(22) << c2->getMileageText() << endl;
        cout << setw(20) << "Seating"
             << setw(22) << c1->getSeats()
             << setw(22) << c2->getSeats() << endl;
        cout << setw(20) << "Transmission"
             << setw(22) << c1->getTransmission()
             << setw(22) << c2->getTransmission() << endl;
        cout << fixed << setprecision(1);
        cout << setw(20) << "Comfort Score"
             << setw(22) << c1->getComfortScore()
             << setw(22) << c2->getComfortScore() << endl;
        cout << setw(20) << "Efficiency"
             << setw(22) << c1->getEfficiencyScore()
             << setw(22) << c2->getEfficiencyScore() << endl;
        resetNumberFormat();

        printLine();
        string full1 = c1->getBrand() + " " + c1->getModel();
        string full2 = c2->getBrand() + " " + c2->getModel();
        if (full1 == full2) {
            full1 += " (" + c1->getFuelType() + ")";
            full2 += " (" + c2->getFuelType() + ")";
        }

        if (c1->getComfortScore() == c2->getComfortScore())
            cout << "  >> Both cars are equally comfortable." << endl;
        else if (c1->getComfortScore() > c2->getComfortScore())
            cout << "  >> " << full1 << " is more comfortable." << endl;
        else
            cout << "  >> " << full2 << " is more comfortable." << endl;

        if (c1->isElectric() || c2->isElectric())
            cout << "  >> Mileage cannot be compared with an electric car."
                 << endl;
        else if (c1->getMileage() == c2->getMileage())
            cout << "  >> Both cars give the same mileage." << endl;
        else if (c1->getMileage() > c2->getMileage())
            cout << "  >> " << full1 << " gives better mileage." << endl;
        else
            cout << "  >> " << full2 << " gives better mileage." << endl;
    }
};

// ============================================================
// SECTION 8 - STATISTICS MODULE
// Agastya - Data handling using templates
// ============================================================

void showStatistics(CarDatabase& db) {
    printTitle("DATABASE STATISTICS");

    vector<double> prices;
    vector<double> mileages;
    int hatch = 0, sedan = 0, suv = 0, muv = 0;
    int petrol = 0, diesel = 0, cng = 0, electric = 0;

    for (Car* c : db.getCars()) {
        prices.push_back(c->getPrice());
        if (c->getMileage() > 0)
            mileages.push_back(c->getMileage());

        if (c->getCategory() == "Hatchback") hatch++;
        else if (c->getCategory() == "Sedan") sedan++;
        else if (c->getCategory() == "SUV") suv++;
        else if (c->getCategory() == "MUV") muv++;

        if (c->getFuelType() == "Petrol") petrol++;
        else if (c->getFuelType() == "Diesel") diesel++;
        else if (c->getFuelType() == "CNG") cng++;
        else if (c->getFuelType() == "Electric") electric++;
    }

    cout << fixed << setprecision(2);
    cout << "  Total Cars     : " << db.getTotal() << endl;
    cout << "  Cheapest       : Rs. " << findMin(prices) << " Lakhs" << endl;
    cout << "  Most Expensive : Rs. " << findMax(prices) << " Lakhs" << endl;
    cout << "  Average Price  : Rs. " << findAverage(prices) << " Lakhs" << endl;
    cout << "  Best Mileage   : " << findMax(mileages) << " km/l" << endl;
    cout << "  Avg Mileage    : " << findAverage(mileages) << " km/l" << endl;
    resetNumberFormat();

    printSmallTitle("Cars by Category");
    cout << "  Hatchback : " << hatch << " cars" << endl;
    cout << "  Sedan     : " << sedan << " cars" << endl;
    cout << "  SUV       : " << suv   << " cars" << endl;
    cout << "  MUV       : " << muv   << " cars" << endl;

    printSmallTitle("Cars by Fuel Type");
    cout << "  Petrol    : " << petrol   << " cars" << endl;
    cout << "  Diesel    : " << diesel   << " cars" << endl;
    cout << "  CNG       : " << cng      << " cars" << endl;
    cout << "  Electric  : " << electric << " cars" << endl;
}

// ============================================================
// SECTION 9 - BROWSE MODULE
// Arnav - UI and output clarity
// ============================================================

void browseCars(CarDatabase& db) {
    printTitle("BROWSE CARS BY CATEGORY");
    cout << "  1. Hatchback" << endl;
    cout << "  2. Sedan" << endl;
    cout << "  3. SUV" << endl;
    cout << "  4. MUV" << endl;
    cout << "  5. All Cars" << endl;
    printLine('-', 55);
    cout << "  Enter choice (1-5): ";

    string ch = readLine();

    string selected = "";
    if (ch == "1") selected = "Hatchback";
    else if (ch == "2") selected = "Sedan";
    else if (ch == "3") selected = "SUV";
    else if (ch == "4") selected = "MUV";
    else if (ch == "5") selected = "All";
    else {
        cout << "  Invalid choice!" << endl;
        return;
    }

    printTitle("SHOWING: " + selected);
    int count = 0;
    for (Car* c : db.getCars()) {
        if (selected == "All" || c->getCategory() == selected) {
            c->displayDetails();
            count++;
        }
    }
    cout << "\n  Total shown: " << count << " cars" << endl;
}

// ============================================================
// SECTION 10 - PRESCRIPTION MODULE
// Neerav - Decision-making flow
// Arnav - Input collection and validation
// ============================================================

void getPrescription(CarDatabase& db, RecommendationEngine& engine) {
    printTitle("CAR PRESCRIPTION");
    cout << "  Answer the questions below." << endl;
    cout << "  Choose from the options shown." << endl;
    printLine('-', 55);

    double minBudget, maxBudget;
    string fuel, category, usage, transmission;
    int seats;

    // Step 1 - Budget
    bool validBudget = false;
    while (!validBudget) {
        try {
            cout << "\n  Min Budget (Lakhs): ";
            minBudget = readNumber();

            cout << "  Max Budget (Lakhs): ";
            maxBudget = readNumber();

            if (minBudget <= 0 || maxBudget <= 0)
                throw InvalidInputException("Budget must be positive.");
            if (maxBudget < minBudget)
                throw InvalidBudgetException();

            validBudget = true;
        } catch (InvalidBudgetException& e) {
            cout << "  Error: " << e.what() << endl;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        } catch (...) {
            cout << "  Error: Enter a valid number." << endl;
        }
    }

    // Step 2 - Fuel Type
    bool validFuel = false;
    while (!validFuel) {
        try {
            cout << "\n  Fuel Type" << endl;
            cout << "  Options: Petrol | Diesel | CNG | Electric | Any" << endl;
            cout << "  Enter: ";
            fuel = matchOption(readLine(),
                {"Petrol", "Diesel", "CNG", "Electric", "Any"});
            if (fuel == "") {
                throw InvalidInputException(
                    "Invalid fuel. Choose from the options above.");
            }
            validFuel = true;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        }
    }

    // Step 3 - Category
    bool validCat = false;
    while (!validCat) {
        try {
            cout << "\n  Car Category" << endl;
            cout << "  Options: Hatchback | Sedan | SUV | MUV | Any" << endl;
            cout << "  Enter: ";
            category = matchOption(readLine(),
                {"Hatchback", "Sedan", "SUV", "MUV", "Any"});
            if (category == "") {
                throw InvalidInputException(
                    "Invalid category. Choose from the options above.");
            }
            validCat = true;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        }
    }

    // Step 4 - Usage
    bool validUsage = false;
    while (!validUsage) {
        try {
            cout << "\n  Usage Type" << endl;
            cout << "  Options: City | Highway | Family | Adventure | Any" << endl;
            cout << "  Enter: ";
            usage = matchOption(readLine(),
                {"City", "Highway", "Family", "Adventure", "Any"});
            if (usage == "") {
                throw InvalidInputException(
                    "Invalid usage. Choose from the options above.");
            }
            validUsage = true;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        }
    }

    // Step 5 - Transmission
    bool validTrans = false;
    while (!validTrans) {
        try {
            cout << "\n  Transmission" << endl;
            cout << "  Options: Manual | Automatic | Any" << endl;
            cout << "  Enter: ";
            transmission = matchOption(readLine(),
                {"Manual", "Automatic", "Any"});
            if (transmission == "") {
                throw InvalidInputException(
                    "Invalid transmission. Choose Manual, Automatic or Any.");
            }
            validTrans = true;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        }
    }

    // Step 6 - Seats
    bool validSeats = false;
    while (!validSeats) {
        try {
            cout << "\n  Minimum Seats Needed (4 to 9): ";
            double number = readNumber();
            seats = (int)number;
            if (seats != number)
                throw InvalidInputException("Enter a whole number.");
            if (seats < 4 || seats > 9)
                throw InvalidInputException(
                    "Seats must be between 4 and 9.");
            validSeats = true;
        } catch (InvalidInputException& e) {
            cout << "  Error: " << e.what() << endl;
        } catch (...) {
            cout << "  Error: Enter a valid number." << endl;
        }
    }

    // Show budget summary
    printSmallTitle("Budget Summary");
    engine.showBudgetSummary(db.getCars(), minBudget, maxBudget);

    // Show recommendations
    try {
        engine.showRecommendations(db.getCars(), minBudget, maxBudget,
                                   fuel, category, usage,
                                   transmission, seats, 5);
    } catch (NoCarsFoundException& e) {
        cout << "\n  " << e.what() << endl;
        cout << "  Tip: Try a wider budget or select Any for some options." << endl;
    }
}

// ============================================================
// SECTION 11 - COMPARE MODULE
// Arnav - UI flow and output clarity
// ============================================================

void compareModule(CarDatabase& db, RecommendationEngine& engine) {
    printTitle("COMPARE TWO CARS");
    cout << "  Enter first car name (e.g. Swift): ";
    string name1;
    name1 = readLine();
    cout << "  Enter second car name (e.g. Nexon Electric): ";
    string name2;
    name2 = readLine();

    try {
        engine.compareTwoCars(db.getCars(), name1, name2);
    } catch (InvalidInputException& e) {
        cout << "\n  Error: " << e.what() << endl;
    }
}

// ============================================================
// SECTION 12 - MAIN FUNCTION
// Arnav - Main menu and user interface
// ============================================================

int main() {

    // Welcome screen
    printLine('*');
    cout << "*                                                     *" << endl;
    cout << "*      AUTOMATED VEHICLE PRESCRIPTION SYSTEM          *" << endl;
    cout << "*         Find Your Perfect Car With Ease             *" << endl;
    cout << "*                                                     *" << endl;
    cout << "*   Agastya Singh Rawat  |  Arnav Singh  |  Neerav    *" << endl;
    cout << "*                  Batch: 25BT03                      *" << endl;
    cout << "*                                                     *" << endl;
    printLine('*');

    // Load database
    CarDatabase db("car_data.txt");
    RecommendationEngine engine;

    cout << "\n  Loading car database..." << endl;
    db.loadCars();

    // Main menu loop
    bool running = true;
    while (running) {

        printTitle("MAIN MENU");
        cout << "  1. Get Car Prescription" << endl;
        cout << "  2. Browse Cars by Category" << endl;
        cout << "  3. Compare Two Cars" << endl;
        cout << "  4. View Statistics" << endl;
        cout << "  5. Exit" << endl;
        printLine('-', 55);
        cout << "  Enter choice (1-5): ";

        string input = readLine();

        try {
            // Check if input is a number
            bool isNum = !input.empty() && input.size() <= 3;
            for (char ch : input) {
                if (!isdigit(ch)) {
                    isNum = false;
                    break;
                }
            }
            if (!isNum)
                throw InvalidInputException(
                    "Please enter a number between 1 and 5.");

            int choice = stoi(input);

            if (choice == 1) {
                getPrescription(db, engine);
                pauseAndReturn();
            }
            else if (choice == 2) {
                browseCars(db);
                pauseAndReturn();
            }
            else if (choice == 3) {
                compareModule(db, engine);
                pauseAndReturn();
            }
            else if (choice == 4) {
                showStatistics(db);
                pauseAndReturn();
            }
            else if (choice == 5) {
                printTitle("THANK YOU!");
                cout << "  Developed by Agastya, Arnav and Neerav" << endl;
                cout << "  Batch 25BT03 | Drive Safe!" << endl;
                printLine();
                running = false;
            }
            else {
                throw InvalidInputException(
                    "Choice must be between 1 and 5.");
            }

        } catch (InvalidInputException& e) {
            cout << "\n  Error: " << e.what() << endl;
            pauseAndReturn();
        } catch (exception& e) {
            cout << "\n  Unexpected error: " << e.what() << endl;
            pauseAndReturn();
        }
    }

    return 0;
}
