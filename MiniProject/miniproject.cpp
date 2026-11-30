#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <algorithm>
#include <memory>
#include <sstream>
#include <limits>
using namespace std;

// Abstract class
class Event {
protected:
    int id, capacity;
    string name, date, venue, resources;

public:
    Event(int i, string n, string d, string v, int c, string r)
        : id(i), capacity(c), name(n), date(d),
          venue(v), resources(r) {}

    virtual void display() const = 0;
    virtual string type() const = 0;
    virtual ~Event() {}

    int getId() const { return id; }
    int getCapacity() const { return capacity; }
    string getName() const { return name; }
    string getDate() const { return date; }
    string getVenue() const { return venue; }
    string getResources() const { return resources; }
};

// Derived class 1
class TechnicalEvent : public Event {
public:
    TechnicalEvent(int i, string n, string d, string v,
                   int c, string r)
        : Event(i, n, d, v, c, r) {}

    string type() const override { return "Technical"; }

    void display() const override {
        cout << "\nID: " << id << "\nName: " << name
             << "\nCategory: Technical\nDate: " << date
             << "\nVenue: " << venue << "\nResources: " << resources
             << "\nCapacity: " << capacity << '\n';
    }
};

// Derived class 2
class CulturalEvent : public Event {
public:
    CulturalEvent(int i, string n, string d, string v,
                  int c, string r)
        : Event(i, n, d, v, c, r) {}

    string type() const override { return "Cultural"; }

    void display() const override {
        cout << "\nID: " << id << "\nName: " << name
             << "\nCategory: Cultural\nDate: " << date
             << "\nVenue: " << venue << "\nResources: " << resources
             << "\nCapacity: " << capacity << '\n';
    }
};

struct Registration {
    int eventId;
    string rollNo, studentName;
};

class CampusEventSystem {

    // STL map stores events according to their ID.
    map<int, unique_ptr<Event>> events;

    vector<Registration> registrations;

    // STL set prevents duplicate registrations.
    set<pair<int, string>> registeredStudents;

    int readNumber(const string &message) {
        int n;

        while (true) {
            cout << message;

            if (cin >> n) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return n;
            }

            cout << "Enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Save event details into file.
    void saveEvents() {
        ofstream file("events.txt");

        for (const auto &item : events) {
            const Event *e = item.second.get();

            file << e->getId() << '|'
                 << e->type() << '|'
                 << e->getName() << '|'
                 << e->getDate() << '|'
                 << e->getVenue() << '|'
                 << e->getCapacity() << '|'
                 << e->getResources() << '\n';
        }
    }

    // Save registrations into file.
    void saveRegistrations() {
        ofstream file("registrations.txt");

        for (const Registration &r : registrations)
            file << r.eventId << '|'
                 << r.rollNo << '|'
                 << r.studentName << '\n';
    }

    // Load saved events from file.
    void loadEvents() {
        ifstream file("events.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string category, name, date, venue, resources;
            int id, capacity;
            char sep;

            if (!(ss >> id >> sep))
                continue;

            getline(ss, category, '|');
            getline(ss, name, '|');
            getline(ss, date, '|');
            getline(ss, venue, '|');

            if (!(ss >> capacity >> sep))
                continue;

            getline(ss, resources);

            if (category == "Technical")
                events[id] = make_unique<TechnicalEvent>(
                    id, name, date, venue, capacity, resources);

            else if (category == "Cultural")
                events[id] = make_unique<CulturalEvent>(
                    id, name, date, venue, capacity, resources);
        }
    }

    // Load previous registrations.
    void loadRegistrations() {
        ifstream file("registrations.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            Registration r;
            char sep;

            if (!(ss >> r.eventId >> sep))
                continue;

            getline(ss, r.rollNo, '|');
            getline(ss, r.studentName);

            if (events.count(r.eventId)) {
                registrations.push_back(r);
                registeredStudents.insert(
                    {r.eventId, r.rollNo});
            }
        }
    }

    int registeredCount(int id) const {
        int count = 0;

        for (const auto &r : registrations)
            if (r.eventId == id)
                count++;

        return count;
    }

    // Add default events for first-time execution.
    void addSampleEvents() {
        if (!events.empty())
            return;

        events[101] = make_unique<TechnicalEvent>(
            101, "Coding Competition", "20-11-2026",
            "Computer Lab 2", 40, "Computers, Internet");

        events[102] = make_unique<CulturalEvent>(
            102, "Cultural Day", "25-11-2026",
            "Open Air Stage", 150, "Stage, Speakers");

        events[103] = make_unique<TechnicalEvent>(
            103, "Project Exhibition", "28-11-2026",
            "Main Auditorium", 80, "Projector, Tables");

        saveEvents();
    }

public:

    CampusEventSystem() {
        loadEvents();
        addSampleEvents();
        loadRegistrations();
    }

    // Display all events.
    void viewEvents() {
        cout << "\n---------- AVAILABLE EVENTS ----------\n";

        if (events.empty()) {
            cout << "No events available.\n";
            return;
        }

        // Runtime polymorphism.
        for (const auto &item : events) {
            item.second->display();

            cout << "Registered: "
                 << registeredCount(item.first);

            cout << "\nSeats left: "
                 << item.second->getCapacity()
                    - registeredCount(item.first);

            cout << "\n--------------------------------------\n";
        }
    }

    // Register a student.
    void registerStudent() {
        int id = readNumber("\nEnter event ID: ");

        auto it = events.find(id);

        if (it == events.end()) {
            cout << "Event not found.\n";
            return;
        }

        if (registeredCount(id) >=
            it->second->getCapacity()) {
            cout << "This event is full.\n";
            return;
        }

        string roll, name;

        cout << "Enter student USN/Roll No: ";
        getline(cin, roll);

        cout << "Enter student name: ";
        getline(cin, name);

        if (roll.empty() || name.empty()) {
            cout << "Details cannot be empty.\n";
            return;
        }

        if (registeredStudents.count({id, roll})) {
            cout << "Student is already registered for this event.\n";
            return;
        }

        registrations.push_back({id, roll, name});

        registeredStudents.insert({id, roll});

        saveRegistrations();

        cout << "Registration completed successfully!\n";
    }

    // Cancel registration.
    void cancelRegistration() {
        int id = readNumber("\nEnter event ID: ");

        string roll;

        cout << "Enter student USN/Roll No: ";
        getline(cin, roll);

        for (auto it = registrations.begin();
             it != registrations.end(); ++it) {

            if (it->eventId == id && it->rollNo == roll) {

                registrations.erase(it);

                registeredStudents.erase({id, roll});

                saveRegistrations();

                cout << "Registration cancelled.\n";
                return;
            }
        }

        cout << "Registration not found.\n";
    }

    // Add a new event.
    void addEvent() {
        int id = readNumber("\nEnter new event ID: ");

        if (events.count(id)) {
            cout << "That event ID already exists.\n";
            return;
        }

        cout << "1. Technical Event\n";
        cout << "2. Cultural Event\n";

        int choice = readNumber("Choose category: ");

        if (choice != 1 && choice != 2) {
            cout << "Invalid category.\n";
            return;
        }

        string name, date, venue, resources;

        cout << "Event name: ";
        getline(cin, name);

        cout << "Date (DD-MM-YYYY): ";
        getline(cin, date);

        cout << "Venue: ";
        getline(cin, venue);

        int capacity = readNumber("Maximum participants: ");

        if (capacity <= 0) {
            cout << "Capacity must be greater than zero.\n";
            return;
        }

        cout << "Required resources: ";
        getline(cin, resources);

        if (name.empty() || date.empty() ||
            venue.empty() || resources.empty()) {
            cout << "Please fill in all details.\n";
            return;
        }

        if (choice == 1)
            events[id] = make_unique<TechnicalEvent>(
                id, name, date, venue, capacity, resources);

        else
            events[id] = make_unique<CulturalEvent>(
                id, name, date, venue, capacity, resources);

        saveEvents();

        cout << "Event added successfully.\n";
    }

    // Display sorted registration report.
    void registrationReport() {
        cout << "\n========== REGISTRATION REPORT ==========\n";

        for (const auto &item : events) {

            vector<Registration> list;

            for (const auto &r : registrations)
                if (r.eventId == item.first)
                    list.push_back(r);

            // Sort students alphabetically.
            sort(list.begin(), list.end(),
                [](const Registration &a,
                   const Registration &b) {
                    return a.studentName < b.studentName;
                });

            cout << "\nEvent: "
                 << item.second->getName()
                 << " (" << item.second->type() << ")\n";

            cout << "Roll Number\tStudent Name\n";

            if (list.empty())
                cout << "No registrations yet.\n";

            for (const auto &r : list)
                cout << r.rollNo << "\t\t"
                     << r.studentName << '\n';

            cout << "Participants: " << list.size()
                 << "/" << item.second->getCapacity();

            cout << "\nVenue: " << item.second->getVenue();

            cout << "\nResources: "
                 << item.second->getResources();

            cout << "\n-----------------------------------------\n";
        }
    }

    // Main menu.
    void run() {
        int choice;

        do {
            cout << "\n========================================\n";
            cout << "    CAMPUS EVENT REGISTRATION SYSTEM\n";
            cout << "========================================\n";

            cout << "1. View Events\n";
            cout << "2. Register Student\n";
            cout << "3. Cancel Registration\n";
            cout << "4. Add New Event (Coordinator)\n";
            cout << "5. View Sorted Registration Report\n";
            cout << "0. Exit\n";

            cout << "========================================\n";

            choice = readNumber("Enter your choice: ");

            switch (choice) {

                case 1:
                    viewEvents();
                    break;

                case 2:
                    registerStudent();
                    break;

                case 3:
                    cancelRegistration();
                    break;

                case 4:
                    addEvent();
                    break;

                case 5:
                    registrationReport();
                    break;

                case 0:
                    cout << "Thank you for using the system.\n";
                    break;

                default:
                    cout << "Invalid choice. Try again.\n";
            }

        } while (choice != 0);
    }
};

int main() {
    CampusEventSystem system;
    system.run();

    return 0;
}