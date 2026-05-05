#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>
using namespace std;

// ==================== ENUMS ====================
enum TransportType { BUS = 1, TRAIN = 2, FLIGHT = 3 };

enum BusClass { BUS_SEATER = 1, BUS_SEMI_SLEEPER = 2, BUS_SLEEPER = 3 };
enum TrainClass { TRAIN_SLEEPER = 1, TRAIN_AC2 = 2, TRAIN_AC1 = 3 };
enum FlightClass { FLIGHT_ECONOMY = 1, FLIGHT_BUSINESS = 2, FLIGHT_FIRST = 3 };

// ==================== CUSTOM EXCEPTIONS (Exception Handling) ====================
class BookingException : public runtime_error {
public:
    BookingException(const string& msg) : runtime_error(msg) {}
};

class InvalidInputException : public BookingException {
public:
    InvalidInputException(const string& msg) : BookingException("Invalid Input: " + msg) {}
};

class SeatUnavailableException : public BookingException {
public:
    int requested;
    int available;
    SeatUnavailableException(int req, int avail)
        : BookingException("Seat Unavailable: Requested " + to_string(req)
                           + " but only " + to_string(avail) + " seat(s) available."),
          requested(req), available(avail) {}
};

// ==================== PASSENGER CLASS (Encapsulation) ====================
class Passenger {
private:
    string name;
    int age;
    string gender;
    string phone;
    string idProof;

public:
    Passenger() : name(""), age(0), gender(""), phone(""), idProof("") {}

    Passenger(string n, int a, string g, string p, string id)
        : name(n), age(a), gender(g), phone(p), idProof(id) {}

    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getPhone() const { return phone; }
    string getIdProof() const { return idProof; }

    // Setters
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(string g) { gender = g; }
    void setPhone(string p) { phone = p; }
    void setIdProof(string id) { idProof = id; }

    void inputDetails() {
        cout << "  Enter Name: ";
        getline(cin, name);
        cout << "  Enter Age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Enter Gender (M/F): ";
        getline(cin, gender);
        cout << "  Enter Phone: ";
        getline(cin, phone);
        cout << "  Enter ID Proof No: ";
        getline(cin, idProof);
    }

    void display() const {
        cout << "  Name: " << name << " | Age: " << age
             << " | Gender: " << gender << " | Phone: " << phone
             << " | ID: " << idProof << endl;
    }

    string serialize() const {
        return name + "|" + to_string(age) + "|" + gender + "|" + phone + "|" + idProof;
    }
};

// ==================== ABSTRACT BASE CLASS (Abstraction + Polymorphism) ====================
class Transport {
protected:
    string vehicleId;
    string source;
    string destination;
    string departure;
    string arrival;
    int totalSeats;
    int availableSeats;
    double basePrice;

public:
    Transport() : totalSeats(0), availableSeats(0), basePrice(0.0) {}

    Transport(string vid, string src, string dest, string dep, string arr, int seats, double price)
        : vehicleId(vid), source(src), destination(dest), departure(dep),
          arrival(arr), totalSeats(seats), availableSeats(seats), basePrice(price) {}

    virtual ~Transport() {}

    // Pure virtual functions (Abstraction)
    virtual string getType() const = 0;
    virtual void displaySchedule() const = 0;
    virtual double calculateFare(int classType) const = 0;
    virtual string getClassName(int classType) const = 0;

    // Common methods
    string getVehicleId() const { return vehicleId; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    int getAvailableSeats() const { return availableSeats; }
    double getBasePrice() const { return basePrice; }

    bool bookSeat() {
        if (availableSeats > 0) { availableSeats--; return true; }
        return false;
    }

    // Book multiple seats at once; throws SeatUnavailableException if not enough
    void bookMultipleSeats(int count) {
        if (count <= 0) throw InvalidInputException("Number of tickets must be at least 1.");
        if (count > availableSeats)
            throw SeatUnavailableException(count, availableSeats);
        availableSeats -= count;
    }

    void cancelSeat() { if (availableSeats < totalSeats) availableSeats++; }

    void cancelMultipleSeats(int count) {
        availableSeats = min(totalSeats, availableSeats + count);
    }

    virtual string serialize() const {
        return vehicleId + "|" + source + "|" + destination + "|" + departure + "|"
               + arrival + "|" + to_string(totalSeats) + "|" + to_string(availableSeats)
               + "|" + to_string(basePrice);
    }
};

// ==================== BUS CLASS (Inheritance) ====================
class Bus : public Transport {
private:
    string busOperator;
    bool hasAC;
    bool hasWifi;

public:
    Bus() : busOperator(""), hasAC(false), hasWifi(false) {}

    Bus(string vid, string src, string dest, string dep, string arr,
        int seats, double price, string op, bool ac, bool wifi)
        : Transport(vid, src, dest, dep, arr, seats, price),
          busOperator(op), hasAC(ac), hasWifi(wifi) {}

    string getType() const override { return "BUS"; }

    string getClassName(int classType) const override {
        switch (classType) {
            case BUS_SEATER: return "Seater";
            case BUS_SEMI_SLEEPER: return "Semi-Sleeper";
            case BUS_SLEEPER: return "Sleeper";
            default: return "Seater";
        }
    }

    double calculateFare(int classType) const override {
        switch (classType) {
            case BUS_SEATER: return basePrice;
            case BUS_SEMI_SLEEPER: return basePrice * 1.5;
            case BUS_SLEEPER: return basePrice * 2.0;
            default: return basePrice;
        }
    }

    void displaySchedule() const override {
        cout << "  -----------------------------------------------" << endl;
        cout << "  Bus ID    : " << vehicleId << endl;
        cout << "  Operator  : " << busOperator << endl;
        cout << "  Route     : " << source << " -> " << destination << endl;
        cout << "  Departure : " << departure << " | Arrival: " << arrival << endl;
        cout << "  Seats Left: " << availableSeats << "/" << totalSeats << endl;
        cout << "  AC: " << (hasAC ? "Yes" : "No") << " | WiFi: " << (hasWifi ? "Yes" : "No") << endl;
        cout << "  Fares -> Seater: Rs." << calculateFare(1)
             << " | Semi-Sleeper: Rs." << calculateFare(2)
             << " | Sleeper: Rs." << calculateFare(3) << endl;
        cout << "  -----------------------------------------------" << endl;
    }
};

// ==================== TRAIN CLASS (Inheritance) ====================
class Train : public Transport {
private:
    string trainName;
    int numCoaches;
    bool hasPantry;

public:
    Train() : trainName(""), numCoaches(0), hasPantry(false) {}

    Train(string vid, string src, string dest, string dep, string arr,
          int seats, double price, string tname, int coaches, bool pantry)
        : Transport(vid, src, dest, dep, arr, seats, price),
          trainName(tname), numCoaches(coaches), hasPantry(pantry) {}

    string getType() const override { return "TRAIN"; }

    string getClassName(int classType) const override {
        switch (classType) {
            case TRAIN_SLEEPER: return "Sleeper";
            case TRAIN_AC2: return "AC 2-Tier";
            case TRAIN_AC1: return "AC 1st Class";
            default: return "Sleeper";
        }
    }

    double calculateFare(int classType) const override {
        switch (classType) {
            case TRAIN_SLEEPER: return basePrice;
            case TRAIN_AC2: return basePrice * 2.5;
            case TRAIN_AC1: return basePrice * 4.0;
            default: return basePrice;
        }
    }

    void displaySchedule() const override {
        cout << "  -----------------------------------------------" << endl;
        cout << "  Train No  : " << vehicleId << endl;
        cout << "  Name      : " << trainName << endl;
        cout << "  Route     : " << source << " -> " << destination << endl;
        cout << "  Departure : " << departure << " | Arrival: " << arrival << endl;
        cout << "  Seats Left: " << availableSeats << "/" << totalSeats << endl;
        cout << "  Coaches: " << numCoaches << " | Pantry: " << (hasPantry ? "Yes" : "No") << endl;
        cout << "  Fares -> Sleeper: Rs." << calculateFare(1)
             << " | AC-2: Rs." << calculateFare(2)
             << " | AC-1: Rs." << calculateFare(3) << endl;
        cout << "  -----------------------------------------------" << endl;
    }
};

// ==================== FLIGHT CLASS (Inheritance) ====================
class Flight : public Transport {
private:
    string airline;
    string aircraftType;
    bool hasMeal;

public:
    Flight() : airline(""), aircraftType(""), hasMeal(false) {}

    Flight(string vid, string src, string dest, string dep, string arr,
           int seats, double price, string aline, string atype, bool meal)
        : Transport(vid, src, dest, dep, arr, seats, price),
          airline(aline), aircraftType(atype), hasMeal(meal) {}

    string getType() const override { return "FLIGHT"; }

    string getClassName(int classType) const override {
        switch (classType) {
            case FLIGHT_ECONOMY: return "Economy";
            case FLIGHT_BUSINESS: return "Business";
            case FLIGHT_FIRST: return "First Class";
            default: return "Economy";
        }
    }

    double calculateFare(int classType) const override {
        switch (classType) {
            case FLIGHT_ECONOMY: return basePrice;
            case FLIGHT_BUSINESS: return basePrice * 2.5;
            case FLIGHT_FIRST: return basePrice * 5.0;
            default: return basePrice;
        }
    }

    void displaySchedule() const override {
        cout << "  -----------------------------------------------" << endl;
        cout << "  Flight No : " << vehicleId << endl;
        cout << "  Airline   : " << airline << endl;
        cout << "  Aircraft  : " << aircraftType << endl;
        cout << "  Route     : " << source << " -> " << destination << endl;
        cout << "  Departure : " << departure << " | Arrival: " << arrival << endl;
        cout << "  Seats Left: " << availableSeats << "/" << totalSeats << endl;
        cout << "  Meal: " << (hasMeal ? "Included" : "Not Included") << endl;
        cout << "  Fares -> Economy: Rs." << calculateFare(1)
             << " | Business: Rs." << calculateFare(2)
             << " | First: Rs." << calculateFare(3) << endl;
        cout << "  -----------------------------------------------" << endl;
    }
};

// ==================== TICKET CLASS ====================
class Ticket {
private:
    int ticketId;
    Passenger* passenger;   // Dynamic memory
    Transport* transport;
    int classType;
    double fare;
    string bookingDate;
    bool isCancelled;

public:
    Ticket() : ticketId(0), passenger(nullptr), transport(nullptr),
               classType(0), fare(0.0), bookingDate(""), isCancelled(false) {}

    Ticket(int tid, Passenger* p, Transport* t, int cls, double f, string date)
        : ticketId(tid), passenger(p), transport(t), classType(cls),
          fare(f), bookingDate(date), isCancelled(false) {}

    ~Ticket() {}

    int getTicketId() const { return ticketId; }
    Passenger* getPassenger() const { return passenger; }
    Transport* getTransport() const { return transport; }
    int getClassType() const { return classType; }
    double getFare() const { return fare; }
    bool getIsCancelled() const { return isCancelled; }

    void cancel() { isCancelled = true; }

    void display() const {
        cout << "\n  ============= TICKET =============" << endl;
        cout << "  Ticket ID   : TKT-" << ticketId << endl;
        cout << "  Status      : " << (isCancelled ? "CANCELLED" : "CONFIRMED") << endl;
        cout << "  Transport   : " << transport->getType() << " (" << transport->getVehicleId() << ")" << endl;
        cout << "  Class       : " << transport->getClassName(classType) << endl;
        cout << "  Route       : " << transport->getSource() << " -> " << transport->getDestination() << endl;
        cout << "  Fare        : Rs." << fixed << setprecision(2) << fare << endl;
        cout << "  Booking Date: " << bookingDate << endl;
        passenger->display();
        cout << "  ==================================" << endl;
    }

    string serialize() const {
        return to_string(ticketId) + "|" + transport->getType() + "|" + transport->getVehicleId()
               + "|" + to_string(classType) + "|" + to_string(fare) + "|" + bookingDate
               + "|" + (isCancelled ? "1" : "0") + "|" + passenger->serialize();
    }
};

// ==================== LINKED LIST FOR BOOKINGS ====================
struct BookingNode {
    Ticket* ticket;
    BookingNode* next;
    BookingNode(Ticket* t) : ticket(t), next(nullptr) {}
};

class BookingList {
private:
    BookingNode* head;
    int count;

public:
    BookingList() : head(nullptr), count(0) {}

    ~BookingList() {
        BookingNode* curr = head;
        while (curr) {
            BookingNode* temp = curr;
            curr = curr->next;
            delete temp->ticket->getPassenger();
            delete temp->ticket;
            delete temp;
        }
    }

    void addBooking(Ticket* ticket) {
        BookingNode* newNode = new BookingNode(ticket);
        if (!head) {
            head = newNode;
        } else {
            BookingNode* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    Ticket* findTicket(int ticketId) {
        BookingNode* curr = head;
        while (curr) {
            if (curr->ticket->getTicketId() == ticketId)
                return curr->ticket;
            curr = curr->next;
        }
        return nullptr;
    }

    void displayAll() const {
        if (!head) {
            cout << "\n  No bookings found.\n";
            return;
        }
        BookingNode* curr = head;
        while (curr) {
            curr->ticket->display();
            curr = curr->next;
        }
    }

    void displayActive() const {
        bool found = false;
        BookingNode* curr = head;
        while (curr) {
            if (!curr->ticket->getIsCancelled()) {
                curr->ticket->display();
                found = true;
            }
            curr = curr->next;
        }
        if (!found) cout << "\n  No active bookings found.\n";
    }

    int getCount() const { return count; }
    BookingNode* getHead() const { return head; }
};

// ==================== STACK FOR BOOKING HISTORY ====================
struct StackNode {
    string action;
    int ticketId;
    StackNode* next;
    StackNode(string a, int tid) : action(a), ticketId(tid), next(nullptr) {}
};

class BookingHistory {
private:
    StackNode* top;
    int size;

public:
    BookingHistory() : top(nullptr), size(0) {}

    ~BookingHistory() {
        while (top) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void push(string action, int ticketId) {
        StackNode* newNode = new StackNode(action, ticketId);
        newNode->next = top;
        top = newNode;
        size++;
    }

    void pop() {
        if (top) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
            size--;
        }
    }

    bool isEmpty() const { return top == nullptr; }

    void displayHistory() const {
        if (!top) {
            cout << "\n  No history available.\n";
            return;
        }
        cout << "\n  ====== BOOKING HISTORY (Recent First) ======\n";
        StackNode* curr = top;
        int i = 1;
        while (curr) {
            cout << "  " << i++ << ". " << curr->action << " - Ticket ID: TKT-" << curr->ticketId << endl;
            curr = curr->next;
        }
        cout << "  =============================================\n";
    }

    int getSize() const { return size; }
};

// ==================== QUEUE FOR WAITING LIST ====================
struct QueueNode {
    Passenger* passenger;
    string transportId;
    int classType;
    TransportType tType;
    QueueNode* next;
    QueueNode(Passenger* p, string tid, int cls, TransportType tt)
        : passenger(p), transportId(tid), classType(cls), tType(tt), next(nullptr) {}
};

class WaitingQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;

public:
    WaitingQueue() : front(nullptr), rear(nullptr), size(0) {}

    ~WaitingQueue() {
        while (front) {
            QueueNode* temp = front;
            front = front->next;
            delete temp->passenger;
            delete temp;
        }
    }

    void enqueue(Passenger* p, string tid, int cls, TransportType tt) {
        QueueNode* newNode = new QueueNode(p, tid, cls, tt);
        if (!rear) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
        cout << "  Added to waiting list. Position: " << size << endl;
    }

    QueueNode* dequeue() {
        if (!front) return nullptr;
        QueueNode* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        size--;
        return temp;
    }

    bool isEmpty() const { return front == nullptr; }

    void displayQueue() const {
        if (!front) {
            cout << "\n  Waiting list is empty.\n";
            return;
        }
        cout << "\n  ====== WAITING LIST ======\n";
        QueueNode* curr = front;
        int pos = 1;
        while (curr) {
            cout << "  " << pos++ << ". " << curr->passenger->getName()
                 << " | Transport: " << curr->transportId
                 << " | Class: " << curr->classType << endl;
            curr = curr->next;
        }
        cout << "  ==========================\n";
    }

    int getSize() const { return size; }
};
// ==================== MAIN BOOKING SYSTEM CLASS ====================
class TravelBookingSystem {
private:
    vector<Transport*> buses;
    vector<Transport*> trains;
    vector<Transport*> flights;
    BookingList bookings;
    BookingHistory history;
    WaitingQueue waitingList;
    int nextTicketId;
    string dataFilePath;
    string reportFilePath;

    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        return to_string(1900 + ltm->tm_year) + "-"
               + to_string(1 + ltm->tm_mon) + "-"
               + to_string(ltm->tm_mday);
    }

    void initializeData() {
        // Sample Buses
        buses.push_back(new Bus("BUS101", "Delhi", "Jaipur", "06:00", "12:00", 40, 500, "Rajasthan Roadways", true, false));
        buses.push_back(new Bus("BUS102", "Mumbai", "Pune", "08:00", "12:00", 36, 400, "MSRTC Shivneri", true, true));
        buses.push_back(new Bus("BUS103", "Bangalore", "Chennai", "22:00", "06:00", 30, 700, "KSRTC Airavat", true, true));
        buses.push_back(new Bus("BUS104", "Hyderabad", "Vizag", "20:00", "08:00", 36, 800, "APSRTC Garuda", true, false));

        // Sample Trains
        trains.push_back(new Train("12952", "Delhi", "Mumbai", "16:55", "08:35", 500, 450, "Rajdhani Express", 18, true));
        trains.push_back(new Train("12301", "Delhi", "Kolkata", "17:00", "10:00", 600, 400, "Howrah Rajdhani", 20, true));
        trains.push_back(new Train("12657", "Chennai", "Bangalore", "06:00", "11:00", 400, 250, "Chennai Mail", 15, true));
        trains.push_back(new Train("12627", "Delhi", "Bangalore", "20:50", "06:40", 550, 700, "Karnataka Exp", 22, true));

        // Sample Flights
        flights.push_back(new Flight("AI101", "Delhi", "Mumbai", "06:00", "08:15", 180, 3500, "Air India", "Boeing 737", true));
        flights.push_back(new Flight("6E205", "Bangalore", "Delhi", "10:30", "13:00", 180, 4000, "IndiGo", "Airbus A320", false));
        flights.push_back(new Flight("UK833", "Mumbai", "Kolkata", "14:00", "16:30", 160, 3800, "Vistara", "Boeing 737", true));
        flights.push_back(new Flight("SG441", "Hyderabad", "Chennai", "18:00", "19:30", 180, 2800, "SpiceJet", "Boeing 737", false));
    }

    // Find a transport by its type and vehicle ID (used when loading from file)
    Transport* findTransportById(const string& type, const string& vid) {
        vector<Transport*>* list = nullptr;
        if (type == "BUS") list = &buses;
        else if (type == "TRAIN") list = &trains;
        else if (type == "FLIGHT") list = &flights;
        if (!list) return nullptr;
        for (auto& t : *list) {
            if (t->getVehicleId() == vid) return t;
        }
        return nullptr;
    }

    // Load saved bookings from file so data persists across runs
    void loadBookingsFromFile() {
        ifstream file(dataFilePath);
        if (!file.is_open()) return;
        string line;
        int maxId = 0;
        while (getline(file, line)) {
            // Remove trailing \r if present (Windows line endings)
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            stringstream ss(line);
            string token;
            vector<string> tokens;
            while (getline(ss, token, '|')) tokens.push_back(token);

            // Format: ticketId|type|vehicleId|classType|fare|date|cancelled|name|age|gender|phone|idProof
            if (tokens.size() >= 12) {
                int tid = stoi(tokens[0]);
                string type = tokens[1];
                string vid = tokens[2];
                int cls = stoi(tokens[3]);
                double fare = stod(tokens[4]);
                string date = tokens[5];
                bool cancelled = (tokens[6] == "1");
                string pName = tokens[7];
                int pAge = stoi(tokens[8]);
                string pGender = tokens[9];
                string pPhone = tokens[10];
                string pId = tokens[11];

                if (tid > maxId) maxId = tid;

                // Reconstruct passenger and ticket using dynamic memory
                Passenger* passenger = new Passenger(pName, pAge, pGender, pPhone, pId);
                Transport* transport = findTransportById(type, vid);

                if (transport) {
                    Ticket* ticket = new Ticket(tid, passenger, transport, cls, fare, date);
                    if (cancelled) {
                        ticket->cancel();
                    } else {
                        transport->bookSeat();  // Mark seat as taken
                    }
                    bookings.addBooking(ticket);
                    history.push(cancelled ? "CANCELLED (loaded)" : "BOOKED (loaded)", tid);
                } else {
                    delete passenger;  // Clean up if transport not found
                }
            }
        }
        nextTicketId = maxId + 1;
        file.close();
        if (bookings.getCount() > 0) {
            cout << "  Loaded " << bookings.getCount() << " previous booking(s) from file." << endl;
        }
    }

    void saveBookingToFile(Ticket* ticket) {
        ofstream file(dataFilePath, ios::app);
        if (file.is_open()) {
            file << ticket->serialize() << endl;
            file.close();
        } else {
            cout << "  Warning: Could not save booking to file!" << endl;
        }
    }

    void saveAllBookingsToFile() {
        ofstream file(dataFilePath, ios::trunc);
        if (!file.is_open()) {
            cout << "  Warning: Could not open file for saving!" << endl;
            return;
        }
        BookingNode* curr = bookings.getHead();
        while (curr) {
            file << curr->ticket->serialize() << endl;
            curr = curr->next;
        }
        file.close();
    }

    void displayHeader() {
        cout << "\n";
        cout << "  *****************************************************\n";
        cout << "  *                                                   *\n";
        cout << "  *        TRAVEL BOOKING MANAGEMENT SYSTEM           *\n";
        cout << "  *          Bus | Train | Flight Booking             *\n";
        cout << "  *                                                   *\n";
        cout << "  *****************************************************\n";
    }

    // Safe integer input helper - prevents infinite loops on bad input
    int getValidIntInput(const string& prompt, int minVal, int maxVal) {
        int value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Invalid input! Please enter a number between "
                     << minVal << " and " << maxVal << ".\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= minVal && value <= maxVal) return value;
            cout << "  Out of range! Please enter between " << minVal << " and " << maxVal << ".\n";
        }
    }

    void displayMainMenu() {
        cout << "\n  =============== MAIN MENU ===============\n";
        cout << "  1. Search & Book Ticket\n";
        cout << "  2. Cancel Ticket\n";
        cout << "  3. View My Bookings\n";
        cout << "  4. View Active Bookings\n";
        cout << "  5. View Booking History\n";
        cout << "  6. View Waiting List\n";
        cout << "  7. View All Schedules\n";
        cout << "  8. Generate Booking Report\n";
        cout << "  9. Book Multiple Tickets\n";
        cout << "  10. Exit\n";
        cout << "  =========================================\n";
        cout << "  Enter choice: ";
    }

    void displayTransportMenu() {
        cout << "\n  --- Select Transport Type ---\n";
        cout << "  1. Bus\n";
        cout << "  2. Train\n";
        cout << "  3. Flight\n";
        cout << "  Enter choice: ";
    }

    vector<Transport*>& getTransportList(TransportType type) {
        switch (type) {
            case BUS: return buses;
            case TRAIN: return trains;
            case FLIGHT: return flights;
            default: return buses;
        }
    }

    void displayAvailableTransport(TransportType type) {
        vector<Transport*>& list = getTransportList(type);
        string typeName = (type == BUS) ? "BUS" : (type == TRAIN) ? "TRAIN" : "FLIGHT";
        cout << "\n  ======= Available " << typeName << " Services =======\n";
        for (size_t i = 0; i < list.size(); i++) {
            cout << "\n  [" << (i + 1) << "]";
            list[i]->displaySchedule();
        }
    }

    // Filter and display transport matching source and destination
    vector<Transport*> filterTransport(TransportType type, const string& src, const string& dest) {
        vector<Transport*>& list = getTransportList(type);
        vector<Transport*> filtered;
        for (auto& t : list) {
            // Case-insensitive comparison
            string tSrc = t->getSource();
            string tDest = t->getDestination();
            string inSrc = src;
            string inDest = dest;
            for (auto& c : tSrc) c = tolower(c);
            for (auto& c : tDest) c = tolower(c);
            for (auto& c : inSrc) c = tolower(c);
            for (auto& c : inDest) c = tolower(c);
            if (tSrc == inSrc && tDest == inDest) {
                filtered.push_back(t);
            }
        }
        return filtered;
    }

    Transport* selectTransport(TransportType type, const string& src, const string& dest) {
        vector<Transport*> filtered = filterTransport(type, src, dest);

        if (filtered.empty()) {
            string typeName = (type == BUS) ? "Bus" : (type == TRAIN) ? "Train" : "Flight";
            cout << "\n  ***********************************************************\n";
            cout << "  *  No " << typeName << " services found from \"" << src << "\" to \"" << dest << "\"  *\n";
            cout << "  ***********************************************************\n";

            // Display all available routes for this transport type
            vector<Transport*>& list = getTransportList(type);
            cout << "\n  Here are ALL available " << typeName << " routes:\n";
            cout << "  -----------------------------------------------\n";
            cout << "  " << left << setw(5) << "No." << setw(12) << "ID"
                 << setw(20) << "From" << setw(20) << "To"
                 << setw(10) << "Seats" << "Base Fare" << endl;
            cout << "  -----------------------------------------------\n";
            for (size_t i = 0; i < list.size(); i++) {
                cout << "  " << left << setw(5) << (i + 1)
                     << setw(12) << list[i]->getVehicleId()
                     << setw(20) << list[i]->getSource()
                     << setw(20) << list[i]->getDestination()
                     << setw(10) << list[i]->getAvailableSeats()
                     << "Rs." << list[i]->getBasePrice() << endl;
            }
            cout << "  -----------------------------------------------\n";

            // Let user pick from the available routes or go back
            cout << "\n  Would you like to book from the above routes? (y/n): ";
            char ch;
            cin >> ch;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (ch == 'y' || ch == 'Y') {
                cout << "  Select route number (1-" << list.size() << "): ";
                int pick;
                cin >> pick;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "  Invalid input!\n";
                    return nullptr;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (pick >= 1 && pick <= (int)list.size()) {
                    cout << "\n  Selected route details:\n";
                    list[pick - 1]->displaySchedule();
                    return list[pick - 1];
                }
                cout << "  Invalid selection!\n";
            }
            return nullptr;
        }

        string typeName = (type == BUS) ? "BUS" : (type == TRAIN) ? "TRAIN" : "FLIGHT";
        cout << "\n  ======= Available " << typeName << " Services (" << src << " -> " << dest << ") =======\n";
        for (size_t i = 0; i < filtered.size(); i++) {
            cout << "\n  [" << (i + 1) << "]";
            filtered[i]->displaySchedule();
        }

        cout << "\n  Select option (1-" << filtered.size() << "): ";
        int choice;
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input! Please enter a number.\n";
            return nullptr;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice >= 1 && choice <= (int)filtered.size())
            return filtered[choice - 1];
        cout << "  Invalid selection!\n";
        return nullptr;
    }

    int selectClass(TransportType type) {
        cout << "\n  --- Select Class ---\n";
        if (type == BUS) {
            cout << "  1. Seater\n  2. Semi-Sleeper\n  3. Sleeper\n";
        } else if (type == TRAIN) {
            cout << "  1. Sleeper\n  2. AC 2-Tier\n  3. AC 1st Class\n";
        } else {
            cout << "  1. Economy\n  2. Business\n  3. First Class\n";
        }
        cout << "  Enter choice: ";
        int cls;
        cin >> cls;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (cls >= 1 && cls <= 3) return cls;
        cout << "  Invalid class!\n";
        return -1;
    }

    void bookTicket() {
        try {
            displayTransportMenu();
            int tChoice;
            cin >> tChoice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Please enter a number (1-3).");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (tChoice < 1 || tChoice > 3) {
                throw InvalidInputException("Transport type must be 1, 2, or 3.");
            }

            TransportType tType = static_cast<TransportType>(tChoice);

            // Ask for source and destination
            string source, destination;
            cout << "\n  Enter Source (From): ";
            getline(cin, source);
            if (source.empty()) throw InvalidInputException("Source cannot be empty.");
            cout << "  Enter Destination (To): ";
            getline(cin, destination);
            if (destination.empty()) throw InvalidInputException("Destination cannot be empty.");

            Transport* transport = selectTransport(tType, source, destination);
            if (!transport) return;

            int classType = selectClass(tType);
            if (classType == -1) return;

            double fare = transport->calculateFare(classType);
            cout << "\n  Fare for " << transport->getClassName(classType) << ": Rs."
                 << fixed << setprecision(2) << fare << endl;

            cout << "\n  --- Enter Passenger Details ---\n";
            Passenger* passenger = new Passenger();
            passenger->inputDetails();

            if (transport->getAvailableSeats() > 0) {
                transport->bookSeat();
                Ticket* ticket = new Ticket(nextTicketId++, passenger, transport, classType, fare, getCurrentDate());
                bookings.addBooking(ticket);
                history.push("BOOKED", ticket->getTicketId());
                saveBookingToFile(ticket);

                cout << "\n  *** BOOKING CONFIRMED! ***\n";
                ticket->display();
            } else {
                cout << "\n  No seats available! Add to waiting list? (y/n): ";
                char ch;
                cin >> ch;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (ch == 'y' || ch == 'Y') {
                    waitingList.enqueue(passenger, transport->getVehicleId(), classType, tType);
                } else {
                    delete passenger;
                    cout << "  Booking cancelled.\n";
                }
            }
        } catch (const BookingException& e) {
            cout << "\n  [ERROR] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "\n  [UNEXPECTED ERROR] " << e.what() << "\n";
        }
    }

    // ==================== BOOK MULTIPLE TICKETS ====================
    void bookMultipleTickets() {
        try {
            displayTransportMenu();
            int tChoice;
            cin >> tChoice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Please enter a number (1-3).");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (tChoice < 1 || tChoice > 3)
                throw InvalidInputException("Transport type must be 1, 2, or 3.");

            TransportType tType = static_cast<TransportType>(tChoice);

            string source, destination;
            cout << "\n  Enter Source (From): ";
            getline(cin, source);
            if (source.empty()) throw InvalidInputException("Source cannot be empty.");
            cout << "  Enter Destination (To): ";
            getline(cin, destination);
            if (destination.empty()) throw InvalidInputException("Destination cannot be empty.");

            Transport* transport = selectTransport(tType, source, destination);
            if (!transport) return;

            int classType = selectClass(tType);
            if (classType == -1) return;

            double farePerTicket = transport->calculateFare(classType);
            cout << "\n  Fare per ticket for " << transport->getClassName(classType)
                 << ": Rs." << fixed << setprecision(2) << farePerTicket << endl;
            cout << "  Available Seats: " << transport->getAvailableSeats() << endl;

            cout << "\n  How many tickets do you want to book? ";
            int numTickets;
            cin >> numTickets;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Please enter a valid number of tickets.");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (numTickets <= 0)
                throw InvalidInputException("Number of tickets must be at least 1.");

            // Check seat availability BEFORE collecting passenger details
            if (numTickets > transport->getAvailableSeats()) {
                throw SeatUnavailableException(numTickets, transport->getAvailableSeats());
            }

            double totalFare = farePerTicket * numTickets;
            cout << "\n  *** BOOKING SUMMARY ***" << endl;
            cout << "  Transport  : " << transport->getType() << " (" << transport->getVehicleId() << ")" << endl;
            cout << "  Route      : " << transport->getSource() << " -> " << transport->getDestination() << endl;
            cout << "  Class      : " << transport->getClassName(classType) << endl;
            cout << "  Tickets    : " << numTickets << endl;
            cout << "  Total Fare : Rs." << fixed << setprecision(2) << totalFare << endl;

            cout << "\n  Proceed with booking? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (confirm != 'y' && confirm != 'Y') {
                cout << "  Booking cancelled by user.\n";
                return;
            }

            // Reserve all seats at once (atomic check)
            transport->bookMultipleSeats(numTickets);

            // Now collect passenger details for each ticket
            vector<Ticket*> bookedTickets;
            for (int i = 0; i < numTickets; i++) {
                cout << "\n  --- Passenger " << (i + 1) << " of " << numTickets << " ---\n";
                Passenger* passenger = new Passenger();
                passenger->inputDetails();

                Ticket* ticket = new Ticket(nextTicketId++, passenger, transport,
                                            classType, farePerTicket, getCurrentDate());
                bookings.addBooking(ticket);
                history.push("BOOKED (bulk)", ticket->getTicketId());
                saveBookingToFile(ticket);
                bookedTickets.push_back(ticket);
            }

            // Display all booked tickets
            cout << "\n  *****************************************************";
            cout << "\n  *       ALL " << numTickets << " TICKETS BOOKED SUCCESSFULLY!       *";
            cout << "\n  *****************************************************\n";
            for (auto& t : bookedTickets) {
                t->display();
            }
            cout << "\n  Total Amount: Rs." << fixed << setprecision(2) << totalFare << endl;

        } catch (const SeatUnavailableException& e) {
            cout << "\n  ****************************************************" << endl;
            cout << "  *  BOOKING FAILED - NOT ENOUGH SEATS!              *" << endl;
            cout << "  ****************************************************" << endl;
            cout << "  " << e.what() << endl;
            if (e.available > 0) {
                cout << "  You can book up to " << e.available << " ticket(s) instead." << endl;
            } else {
                cout << "  All seats are fully booked on this service." << endl;
            }
            cout << "  ****************************************************\n";
        } catch (const BookingException& e) {
            cout << "\n  [ERROR] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "\n  [UNEXPECTED ERROR] " << e.what() << "\n";
        }
    }

    void cancelTicket() {
        try {
            cout << "\n  Enter Ticket ID (number only): ";
            int tid;
            cin >> tid;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Please enter a valid numeric Ticket ID.");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Ticket* ticket = bookings.findTicket(tid);
            if (!ticket) {
                throw BookingException("Ticket TKT-" + to_string(tid) + " not found!");
            }
            if (ticket->getIsCancelled()) {
                throw BookingException("Ticket TKT-" + to_string(tid) + " is already cancelled!");
            }

            ticket->cancel();
            ticket->getTransport()->cancelSeat();
            history.push("CANCELLED", tid);
            saveAllBookingsToFile();

            cout << "  *** Ticket TKT-" << tid << " has been CANCELLED. ***\n";
            cout << "  Refund of Rs." << fixed << setprecision(2) << ticket->getFare() * 0.85
                 << " (15% cancellation charge) will be processed.\n";

            // Check waiting list
            if (!waitingList.isEmpty()) {
                cout << "\n  Checking waiting list for next passenger...\n";
                QueueNode* waitNode = waitingList.dequeue();
                if (waitNode) {
                    Transport* t = ticket->getTransport();
                    if (t->getAvailableSeats() > 0) {
                        t->bookSeat();
                        double fare = t->calculateFare(waitNode->classType);
                        Ticket* newTicket = new Ticket(nextTicketId++, waitNode->passenger, t, waitNode->classType, fare, getCurrentDate());
                        bookings.addBooking(newTicket);
                        history.push("BOOKED (from waitlist)", newTicket->getTicketId());
                        saveBookingToFile(newTicket);
                        cout << "  Waitlisted passenger " << waitNode->passenger->getName() << " has been booked!\n";
                        newTicket->display();
                    }
                    delete waitNode;
                }
            }
        } catch (const BookingException& e) {
            cout << "\n  [ERROR] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "\n  [UNEXPECTED ERROR] " << e.what() << "\n";
        }
    }

    void viewAllSchedules() {
        cout << "\n  ============ ALL BUS SERVICES ============\n";
        for (auto& b : buses) b->displaySchedule();
        cout << "\n  ============ ALL TRAIN SERVICES ============\n";
        for (auto& t : trains) t->displaySchedule();
        cout << "\n  ============ ALL FLIGHT SERVICES ============\n";
        for (auto& f : flights) f->displaySchedule();
    }

    void generateReport() {
        // File handling - generate report using absolute path
        ofstream report(reportFilePath);
        if (!report.is_open()) {
            cout << "  Error creating report file at: " << reportFilePath << endl;
            cout << "  Trying current directory instead..." << endl;
            report.open("booking_report.txt");
            if (!report.is_open()) {
                cout << "  Error: Still cannot create report file!\n";
                return;
            }
        }

        report << "============================================\n";
        report << "    TRAVEL BOOKING SYSTEM - REPORT\n";
        report << "    Generated: " << getCurrentDate() << "\n";
        report << "============================================\n\n";

        int totalBookings = bookings.getCount();
        int activeCount = 0, cancelledCount = 0;
        double totalRevenue = 0, refundedAmount = 0;

        BookingNode* curr = bookings.getHead();
        while (curr) {
            Ticket* t = curr->ticket;
            if (t->getIsCancelled()) {
                cancelledCount++;
                refundedAmount += t->getFare() * 0.85;
            } else {
                activeCount++;
                totalRevenue += t->getFare();
            }
            report << "Ticket: TKT-" << t->getTicketId()
                   << " | " << t->getTransport()->getType()
                   << " | " << t->getPassenger()->getName()
                   << " | Rs." << fixed << setprecision(2) << t->getFare()
                   << " | " << (t->getIsCancelled() ? "CANCELLED" : "CONFIRMED")
                   << "\n";
            curr = curr->next;
        }

        report << "\n--- SUMMARY ---\n";
        report << "Total Bookings  : " << totalBookings << "\n";
        report << "Active Bookings : " << activeCount << "\n";
        report << "Cancelled       : " << cancelledCount << "\n";
        report << "Total Revenue   : Rs." << fixed << setprecision(2) << totalRevenue << "\n";
        report << "Refunded        : Rs." << fixed << setprecision(2) << refundedAmount << "\n";
        report << "Waiting List    : " << waitingList.getSize() << "\n";
        report << "History Actions : " << history.getSize() << "\n";
        report.close();

        cout << "\n  Report generated: booking_report.txt\n";
        cout << "  Total Bookings : " << totalBookings << endl;
        cout << "  Active         : " << activeCount << endl;
        cout << "  Cancelled      : " << cancelledCount << endl;
        cout << "  Revenue        : Rs." << fixed << setprecision(2) << totalRevenue << endl;
        cout << "  Waiting        : " << waitingList.getSize() << endl;
    }

public:
    TravelBookingSystem() : nextTicketId(1001) {
        // Set file paths to the same directory as the source code
        dataFilePath = "C:\\THINGS\\letdocode\\bookings.dat";
        reportFilePath = "C:\\THINGS\\letdocode\\booking_report.txt";
        initializeData();
        loadBookingsFromFile();
    }

    ~TravelBookingSystem() {
        for (auto p : buses) delete p;
        for (auto p : trains) delete p;
        for (auto p : flights) delete p;
    }

    void run() {
        displayHeader();
        int choice;
        do {
            displayMainMenu();
            cin >> choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Invalid input! Please enter a number.\n";
                choice = 0;
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            try {
                switch (choice) {
                    case 1: bookTicket(); break;
                    case 2: cancelTicket(); break;
                    case 3: bookings.displayAll(); break;
                    case 4: bookings.displayActive(); break;
                    case 5: history.displayHistory(); break;
                    case 6: waitingList.displayQueue(); break;
                    case 7: viewAllSchedules(); break;
                    case 8: generateReport(); break;
                    case 9: bookMultipleTickets(); break;
                    case 10:
                        saveAllBookingsToFile();
                        cout << "\n  Thank you for using Travel Booking System!\n";
                        cout << "  All bookings saved. Goodbye!\n\n";
                        break;
                    default:
                        cout << "  Invalid choice! Please try again (1-10).\n";
                }
            } catch (const exception& e) {
                cout << "\n  [SYSTEM ERROR] " << e.what() << "\n";
                cout << "  Returning to main menu...\n";
            }
        } while (choice != 10);
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    try {
        srand(time(0));
        TravelBookingSystem* system = new TravelBookingSystem();  // Dynamic allocation
        system->run();
        delete system;
    } catch (const bad_alloc& e) {
        cerr << "  [FATAL] Memory allocation failed: " << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        cerr << "  [FATAL] Unhandled exception: " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << "  [FATAL] Unknown error occurred!" << endl;
        return 1;
    }
    return 0;
}