#include <iostream>
#include <limits>
#include <string>
#include <algorithm>
#include <vector>
#include <memory>
#include <stdexcept>

class InvalidDateError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Invalid date format.";
    }
};

class EventNotFoundError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Event not found.";
    }
};

template <typename T>
class MyArray {
private:
    T* data;
    size_t capacity;
    size_t size;

public:
    MyArray(size_t n) : capacity(n), size(0) {
        data = new T[capacity];
    }

    ~MyArray() {
        delete[] data;
    }

    void addItem(const T& item) {
        if (size < capacity) {
            data[size++] = item;
        }
        else {
            throw std::length_error("Array is full. Cannot add more items.");
        }
    }

    T getItem(size_t index) const {
        if (index < size) {
            return data[index];
        }
        throw std::out_of_range("Index out of range");
    }

    int findItem(const T& obj) const {
        for (size_t i = 0; i < size; ++i) {
            if (data[i] == obj) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    T min() const {
        if (size == 0) {
            throw std::runtime_error("Array is empty");
        }
        T min_val = data[0];
        for (size_t i = 1; i < size; ++i) {
            if (data[i] < min_val) {
                min_val = data[i];
            }
        }
        return min_val;
    }

    T max() const {
        if (size == 0) {
            throw std::runtime_error("Array is empty");
        }
        T max_val = data[0];
        for (size_t i = 1; i < size; ++i) {
            if (data[i] > max_val) {
                max_val = data[i];
            }
        }
        return max_val;
    }

    void sort() {
        std::sort(data, data + size);
    }

    size_t getSize() const {
        return size;
    }
};

class Event {
private:
    std::string date;
    std::string title;
    std::string description;

public:
    Event() : date(""), title(""), description("") {}

    Event(const std::string& Date, const std::string& Title, const std::string& Description)
        : date(Date), title(Title), description(Description) {
    }

    virtual void Display() const = 0;
    virtual void Input() = 0;

    virtual ~Event() {}

    std::string GetDate() const { return date; }
    void SetDate(const std::string& Date) { date = Date; }
    std::string GetTitle() const { return title; }
    void SetTitle(const std::string& Title) { title = Title; }
    std::string GetDescription() const { return description; }
    void SetDescription(const std::string& Description) { description = Description; }

protected:
    void DisplayBase() const {
        std::cout << "Date: " << date << ", Title: " << title << ", Description: " << description;
    }

    void InputBase() {
        try {
            date = InputDate("Enter date (DD.MM.YYYY): ");
            std::cout << "title: ";
            std::getline(std::cin, title);
            std::cout << "description: ";
            std::getline(std::cin, description);
        }
        catch (const InvalidDateError& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    static std::string InputDate(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);
        if (value.empty() || !std::all_of(value.begin(), value.end(), [](char c) { return std::isdigit(c) || c == '.'; })) {
            throw InvalidDateError(); 
        }
        return value;
    }
};

class OneTimeEvent : public Event {
private:
    std::string location;

public:
    OneTimeEvent() : Event(), location("") {}

    OneTimeEvent(const std::string& Date, const std::string& Title, const std::string& Description, const std::string& Location)
        : Event(Date, Title, Description), location(Location) {
    }

    void Input() override {
        InputBase();
        std::cout << "location: ";
        std::getline(std::cin, location);
    }

    void Display() const override {
        DisplayBase();
        std::cout << ", Location: " << location << std::endl;
    }
};

class Calendar {
private:
    std::string location;
    std::string address;
    std::vector<std::unique_ptr<Event>> events;

public:
    Calendar(const std::string& Location, const std::string& Address)
        : location(Location), address(Address) {
    }

    std::string GetLocation() const { return location; }
    std::string GetAddress() const { return address; }

    void AddEvent(std::unique_ptr<Event> event) {
        if (!event) {
            throw std::invalid_argument("Event cannot be null.");
        }
        events.push_back(std::move(event));
        std::cout << "Event added." << std::endl;
    }

    void EditEvent(const std::string& title) {
        for (auto& event : events) {
            if (event->GetTitle() == title) {
                std::cout << "Editing event \"" << title << "\"." << std::endl;
                event->Input();
                return;
            }
        }
        throw EventNotFoundError(); 
    }

    void DisplayEvents() const {
        if (events.empty()) {
            std::cout << "No available events." << std::endl;
        }
        else {
            for (const auto& event : events) {
                event->Display();
            }
        }
    }
};

class AppManager {
private:
    std::vector<Calendar> calendars;

public:
    void RunManager() {
        int choice;
        do {
            try {
                std::cout << "\nCalendar Manager\n"
                    << "1. Create new calendar\n"
                    << "2. Delete calendar\n"
                    << "3. Edit calendar\n"
                    << "4. Select calendar to manage events\n"
                    << "5. Display all exceptions\n"
                    << "6. Exit manager\n";
                choice = ReadInt("Choose an action: ");
                switch (choice) {
                case 1: {
                    std::string location = InputString("location name: ", false);
                    std::string address = InputString("address: ", false);
                    calendars.emplace_back(location, address);
                    std::cout << "Calendar \"" << location << "\" created." << std::endl;
                    break;
                }
                case 2: {
                    std::string location = InputString("location name to delete: ", false);
                    auto it = std::remove_if(calendars.begin(), calendars.end(),
                        [&location](const Calendar& calendar) { return calendar.GetLocation() == location; });

                    if (it != calendars.end()) {
                        calendars.erase(it, calendars.end());
                        std::cout << "Calendar \"" << location << "\" deleted." << std::endl;
                    }
                    else {
                        std::cout << "Calendar with name \"" << location << "\" not found." << std::endl;
                    }
                    break;
                }
                case 3: {
                    std::string oldLocation = InputString("Enter the current location name: ", false);
                    auto it = std::find_if(calendars.begin(), calendars.end(),
                        [&oldLocation](const Calendar& calendar) { return calendar.GetLocation() == oldLocation; });

                    if (it != calendars.end()) {
                        std::string newLocation = InputString("Enter new location name: ", false);
                        std::string newAddress = InputString("Enter new address: ", false);
                        *it = Calendar(newLocation, newAddress);
                        std::cout << "Calendar updated to \"" << newLocation << "\"." << std::endl;
                    }
                    else {
                        std::cout << "Calendar with name \"" << oldLocation << "\" not found." << std::endl;
                    }
                    break;
                }
                case 4: {
                    if (calendars.empty()) {
                        std::cout << "No calendars created. Please create a calendar first." << std::endl;
                    }
                    else {
                        std::cout << "Available calendars:\n";
                        int index = 1;
                        for (const auto& calendar : calendars) {
                            std::cout << index++ << ". " << calendar.GetLocation()
                                << " (Address: " << calendar.GetAddress() << ")\n";
                        }
                        int calendarChoice = ReadInt("Choose calendar number: ");
                        if (calendarChoice >= 1 && calendarChoice < index) {
                            auto it = std::next(calendars.begin(), calendarChoice - 1);
                            it->DisplayEvents();
                        }
                        else {
                            std::cout << "Invalid choice." << std::endl;
                        }
                    }
                    break;
                }
                case 5:
                    try {
                        throw InvalidDateError(); 
                    }
                    catch (const InvalidDateError& e) {
                        std::cout << "Caught Exception: " << e.what() << std::endl;
                    }
                    try {
                        throw EventNotFoundError(); 
                    }
                    catch (const EventNotFoundError& e) {
                        std::cout << "Caught Exception: " << e.what() << std::endl;
                    }
                    break;
                case 6:
                    std::cout << "Exiting manager." << std::endl;
                    break;
                default:
                    std::cout << "Invalid choice. Please try again." << std::endl;
                }
            }
            catch (const std::invalid_argument& e) {
                std::cout << "Invalid argument: " << e.what() << std::endl;
            }
            catch (const std::length_error& e) {
                std::cout << "Length error: " << e.what() << std::endl;
            }
            catch (const std::out_of_range& e) {
                std::cout << "Out of range error: " << e.what() << std::endl;
            }
            catch (const std::exception& e) {
                std::cout << "An error occurred: " << e.what() << std::endl;
            }
            catch (...) {
                std::cout << "An unknown error occurred." << std::endl;
            }
        } while (choice != 6);
    }

    static int ReadInt(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.fail()) {
                std::cout << "Input error. Please try again." << std::endl;
                ClearInput();
            }
            else {
                ClearInput();
                return value;
            }
        }
    }

    static std::string InputString(const std::string& prompt, bool canBeEmpty = true) {
        std::string value;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, value);
            if (!canBeEmpty && value.empty()) {
                std::cout << "This field cannot be empty. Please try again." << std::endl;
            }
            else {
                break;
            }
        }
        return value;
    }

    static void ClearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
};

int main() {
    AppManager appManager;
    try {
        appManager.RunManager();
    }
    catch (const std::exception& e) {
        std::cerr << "A critical error occurred: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "An unknown critical error occurred." << std::endl;
    }
    return 0;
}