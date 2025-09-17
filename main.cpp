#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <algorithm>
#include <fstream> 
#include <sstream>
#include "include/json.hpp"
#include "include/bcrypt.h"
#include <filesystem>
#include <cstdlib>
#include <iomanip>

using namespace std;
using json = nlohmann::json;
namespace fs = std::filesystem;

enum class MealType { BREAKFAST, LUNCH, DINNER };
enum class RStatus { SUCCESS, CANCELLED, FAILED, NOT_PAID };
enum class TransactionType { TRANSFER, PAYMENT };
enum class TransactionStatus { PENDING, COMPLETED, FAILED };
enum class SessionStatus { AUTHENTICATED, ANONYMOUS };
enum class LogLevel {INFO , WARNING , ERROR};

class User;
class Student;
class Admin;
class Meal;
class DiningHall;
class Reservation;
class ShoppingCart;
class Transaction;
class Dataloader;
class JsonManager;
class Logger;



class ConfigPaths {
public:
    fs::path d_config = "config";
    fs::path c_students = d_config / "studentsCsvFile.csv";
    fs::path d_foodservice = d_config / "foodservice";
    fs::path d_sessions = d_config / "sessions";
    fs::path j_admin_config = d_config / "admin_config.json";
    fs::path j_students = d_config / "students.json";
    fs::path j_meals = d_config / "meals.json";
    fs::path j_dininghalls = d_config / "dininghalls.json";
    fs::path d_student_sessions = d_sessions / "students";
    fs::path d_admin_sessions = d_sessions / "admins";
    fs::path j_foodservice_ids = d_foodservice / "ids.json";
    fs::path j_students_log_file = d_config / "students.log";
    fs::path j_admins_log_file = d_config / "admins.log";
    fs::path d_logs = d_config / "logs";
    fs::path t_student_transactions = d_config / "transactions.txt";

    static ConfigPaths& instance() {
        static ConfigPaths instance;
        return instance;
    }

   
    fs::path j_reservations(Student* student = nullptr);

private:
    ConfigPaths() = default;
};

class Logger {
    private:
        static inline ofstream logfile;

        static string currentDateTime() {
            time_t now = time(nullptr);
            char buf[80];
            strftime(buf , sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
            return buf;
        }

        static string levelToString(LogLevel level){
            switch(level){
                case LogLevel::INFO:
                    return "INFO";
                case LogLevel::WARNING:
                    return "WARNING";
                case LogLevel::ERROR:
                    return "ERROR";
                
            }
            return "UNKNOWN";    
        }
    public:
        static void init(const std::string& filename) {
        logfile.open(filename, ios::app);
        if (!logfile.is_open()) {
            cerr << "Failed to open the log file: " << filename << endl;
        }
    }
        static void log(LogLevel level, const std::string& message){
            if(logfile.is_open()){
                logfile << "[" << currentDateTime() << "]" << "[" << levelToString(level) << "]" << message << endl;
            }

            if(level == LogLevel::ERROR) {
                cerr << "EROR:  " << message << endl;
            }
        }

        static void close(){
            if(logfile.is_open()) 
                logfile.close();
        }
};


class User {
protected:
    static int last_user_id;
    int user_id;
    string name;
    string last_name;
    string hashed_password;

public:
    User(const string& name, const string& last_name, const string& password)
        : name(name), last_name(last_name), hashed_password(password) {
        user_id = ++last_user_id;
        set_password(password);
    }

    void set_name(const string& n) {
        name = n;
    }

    void set_last_name(const string& ln) {
        last_name = ln;
    }

    void set_password(const string& plain_password) {
        hashed_password = bcrypt::generateHash(plain_password);
    }

    bool checkPassword(const string& plain_password){
        return bcrypt::validatePassword(plain_password , hashed_password);
    }
       void setHashedPassword(const string& hashed_pass) {
        hashed_password = hashed_pass;
    }

    string getHashedPassword() const {
        return hashed_password;
    }

    int get_user_id() const {
        return user_id;
    }

    string get_name() const {
        return name;
    }

    string get_last_name() const {
        return last_name;
    }

    string get_password() const {
        return hashed_password;
    }

    virtual void print() const {
        cout << "User  ID: " << user_id << "\nName: " << name << " " << last_name << endl;
    }

    virtual string get_type() const {
        return "User ";
    }
};

int User::last_user_id = 0;

class Meal {
private:
    static int last_meal_id;
    int meal_id;
    string name;
    float price;
    bool is_active;
    MealType meal_type;
    vector<string> side_items;

public:
    Meal(const string& name, float price, MealType type)
        : name(name), price(price), meal_type(type), is_active(true) {
        meal_id = ++last_meal_id;
    }

    void set_meal_type(MealType type) {
        meal_type = type;
    }

    void set_name(const string& n) {
        name = n;
    }

    void set_price(float p) {
        price = p;
    }

    bool get_is_active() const {
        return is_active;
    }

    void activate() {
        is_active = true;
    }

    void deactivate() {
        is_active = false;
    }

    bool is_available() const {
        return is_active;
    }

    void add_price(float new_price) {
        price = new_price;
    }

    void add_side_item(const string& item) {
        side_items.push_back(item);
    }

    int get_meal_id() const {
        return meal_id;
    }

    string get_name() const {
        return name;
    }

    MealType get_type() const {
        return meal_type;
    }

    float get_price() const {
        return price;
    }

    const vector<string>& get_side_items() const {
        return side_items;
    }

    void print() const {
        cout << "Meal ID: " << meal_id << "\nName: " << name << "\nPrice: " << price
             << "\nStatus: " << (is_active ? "Active" : "Inactive") << endl;
        cout << "Meal Type: ";
        switch (meal_type) {
            case MealType::BREAKFAST:
                cout << "Breakfast";
                break;
            case MealType::LUNCH:
                cout << "Lunch";
                break;
            case MealType::DINNER:
                cout << "Dinner";
                break;
        }
        cout << endl;
    }
};

int Meal::last_meal_id = 0;

class DiningHall {
private:
    static int last_hall_id;
    int hall_id;
    string name;
    string address;
    int capacity;

public:
    DiningHall(const string& name, const string& address, int capacity)
        : name(name), address(address), capacity(capacity) {
        hall_id = ++last_hall_id;
    }

    void set_name(const string& n) {
        name = n;
    }

    void set_address(const string& a) {
        address = a;
    }

    void set_capacity(int c) {
        capacity = c;
    }

    int get_hall_id() const {
        return hall_id;
    }

    string get_name() const {
        return name;
    }

    string get_address() const {
        return address;
    }

    int get_capacity() const {
        return capacity;
    }

    void print() const {
        cout << "Hall ID: " << hall_id << "\nName: " << name << "\nAddress: " << address
             << "\nCapacity: " << capacity << endl;
    }
};

int DiningHall::last_hall_id = 0;

class Student;

class Reservation {
private:
    static int last_reservation_id;
    int reservation_id;
    shared_ptr<Student> student;
    shared_ptr<const DiningHall> dining_hall;
    shared_ptr<Meal> meal;
    RStatus status;
    time_t created_at;

public:
    Reservation(shared_ptr<Student> s,shared_ptr<Meal> m, shared_ptr<const DiningHall> h)
        : student(s), meal(m),dining_hall(h), status(RStatus::NOT_PAID) {
        reservation_id = ++last_reservation_id;
        created_at = time(nullptr);
    }

    void set_status(RStatus new_status) {
        status = new_status;
    }

    void set_meal(shared_ptr<Meal> m) {
        meal = m;
    }

    void set_dining_hall(shared_ptr<const DiningHall> h) {
        dining_hall = h;
    }

    void set_created_at(time_t t) {
        created_at = t;
    }

    int get_reservation_id() const {
        return reservation_id;
    }

    RStatus get_status() const {
        return status;
    }

    shared_ptr<Meal> get_meal() const {
        return meal;
    }

    shared_ptr<const DiningHall> get_dining_hall() const {
        return dining_hall;
    }

    shared_ptr<Student> get_student() const {
        return student;
    }

    void print() const;
};

int Reservation::last_reservation_id = 0;

class Student : public User, public enable_shared_from_this<Student> {
private:
    string student_id;
    string phone;
    string email;
    float balance;
    bool is_active;
    vector<shared_ptr<Reservation>> reservations;
    vector<Transaction> transactions;

public:
    Student(const string& name, const string& last_name, const string& password,
            const string& student_id, const string& email, const string& phone)
        : User(name, last_name, password), student_id(student_id), email(email),
          phone(phone), balance(0.0), is_active(true) {}

    void set_student_id(const string& sid) {
        student_id = sid;
    }

    void set_name(const string& n) {
        name = n;
    }

    void set_email(const string& e) {
        email = e;
    }

    void set_phone(const string& ph) {
        phone = ph;
    }

    void set_balance(float b) {
        balance = b;
    }

    void set_is_active(bool active) {
        is_active = active;
    }
    void set_user_id(int id){
        user_id = id;
    }
    void setHashedPassword(const string& hashed_pass){
        hashed_password = hashed_pass;
    }
    void addTransaction(const Transaction& t){
        transactions.push_back(t);
    }
    void addReservation(shared_ptr<Reservation> reservation){
        reservations.push_back(reservation);
    }

    // Getters
    string get_student_id() const {
        return student_id;
    }

    string get_email() const {
        return email;
    }

    string get_phone() const {
        return phone;
    }

    float get_balance() const {
        return balance;
    }
    string get_hashed_password() const{
        return hashed_password;
    }
    bool get_is_active() const{
        return is_active;
    }

    void activate() {
        is_active = true;
    }

    void deactivate() {
        is_active = false;
    }
    const vector<Transaction>& getTransactions() const {
        return transactions;
    }

    vector<shared_ptr<Reservation>> get_reservations() {
        return reservations;
    }

    void reserve_meal(shared_ptr<Meal> meal, shared_ptr<DiningHall> hall) {
        if (!is_active) {
            cout << "Account inactive. Cannot reserve meal." << endl;
            return;
        }

        if (balance < meal->get_price()) {
            cout << "Insufficient balance!" << endl;
            return;
        }

        if (!meal->is_available()) {
            cout << "Meal is not available!" << endl;
            return;
        }

        balance -= meal->get_price();
        reservations.push_back(make_shared<Reservation>(shared_from_this(), meal , hall));
        cout << "Meal reserved successfully!" << endl;
    }

       bool cancel_reservation(int reservation_id) {
        for (auto& res : reservations) {
            if (res->get_reservation_id() == reservation_id && res->get_status() == RStatus::SUCCESS) {
                res->set_status(RStatus::CANCELLED);
                balance += res->get_meal()->get_price();
                cout << "Reservation cancelled successfully." << endl;
                return true;
            }
        }
        cout << "No active reservation found for this ID." << endl;
        return false;
    }

    void print() const override {
        cout << "Student ID: " << student_id << endl;
        cout << "Email: " << email << endl;
        cout << "Phone: " << phone << endl;
        cout << "Balance: " << balance << endl;
        cout << "Active: " << (is_active ? "Yes" : "No") << endl;
    }
};

fs::path ConfigPaths::j_reservations(Student* student) {
    if (student) {
        return ConfigPaths::instance().d_student_sessions / (student->get_student_id() + "_reservations.json");
    }
    return ConfigPaths::instance().d_student_sessions / "reservations.json";
}
class Admin : public User {
public:
    Admin(const string& name, const string& last_name, const string& password)
        : User(name, last_name, password) {}

    void print() const override {
        cout << "Admin Account\n";
        User::print();
    }

    string get_type() const override {
        return "Admin";
    }
};

class Transaction {
private:
    static int last_transaction_id;
    int _transactionID;
    string _trackingCode;
    double _amount;
    TransactionType _type;
    TransactionStatus _status;
    time_t _createdAt;

public:
    Transaction(float amount = 0.0, TransactionType type = TransactionType::PAYMENT,
                TransactionStatus status = TransactionStatus::PENDING,
                string tracking = "")
        : _amount(amount), _type(type), _status(status), _trackingCode(tracking) {
        _transactionID = ++last_transaction_id;
        _createdAt = time(nullptr);
    }

    int get_transaction_id() const {
        return _transactionID;
    }

    string get_tracking_code() const {
        return _trackingCode;
    }

    float get_amount() const {
        return _amount;
    }

    TransactionType get_type() const {
        return _type;
    }

    TransactionStatus get_status() const {
        return _status;
    }

    time_t get_created_at() const {
        return _createdAt;
    }

    void set_tracking_code(const string& code) {
        _trackingCode = code;
    }

    void set_amount(float amt) {
        _amount = amt;
    }

    void set_type(TransactionType type) {
        _type = type;
    }

    void set_status(TransactionStatus status) {
        _status = status;
    }

    void print() const {
        cout << "Transaction ID: " << _transactionID << "\nAmount: " << _amount
             << "\nTracking Code: " << _trackingCode << "\nStatus: " << static_cast<int>(_status)
             << "\nCreated At: " << ctime(&_createdAt);
    }
    
};
int Transaction::last_transaction_id = 1;


class ShoppingCart {
private:
    vector<shared_ptr<Reservation>> _reservations;

public:
    void addReservation(shared_ptr<Reservation> reservation) {
        _reservations.push_back(reservation);
        cout << "Added to shopping cart" << endl;
    }

    void removeReservation(int reservationID) {
        _reservations.erase(remove_if(_reservations.begin(), _reservations.end(),[reservationID](const shared_ptr<Reservation>& r) { return r->get_reservation_id() == reservationID;}),_reservations.end());
        }

    void viewShoppingCartItems() const {
        for (const auto& r : _reservations) {
            r->print();
        }
    }


    void clear() {
        _reservations.clear();
        cout << "Shopping cart is empty." << endl;
    }

    vector<shared_ptr<Reservation>> getReservations() const {
        return _reservations;
    }

    void confirm(){
        for(auto& r: _reservations){
            auto student = r->get_student();
            if(student->get_balance() >= r->get_meal()->get_price()){
               student->set_balance(student->get_balance() - r->get_meal()->get_price());
               r->set_status(RStatus::SUCCESS);

               Transaction t(r->get_meal()->get_price(), TransactionType::PAYMENT , TransactionStatus::COMPLETED, "TRX" + to_string(rand()% 10000));
                student->addTransaction(t);


                student->addReservation(r);
                Logger::log(LogLevel::INFO, "Reservation confirmed for student " + student->get_student_id() + ", Meal: " + r->get_meal()->get_name());

        
            }
            else{
                Logger::log(LogLevel::WARNING ,"Insufficient balance for student " + student->get_student_id() + " to confirm reservation");
                cout << "balance is not enough for reservation ID: " << r->get_reservation_id() << endl;
                r->set_status(RStatus::FAILED);
            }
        }
        _reservations.clear();
        Logger::log(LogLevel::INFO , "shopping cart confirmed");
        cout << "Shopping cart confirmed! \n";
    }
};


class Storage {
private:
    static unique_ptr<Storage> _instance;

    Storage() = default;
    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

public:
    vector<shared_ptr<Student>> students;
    vector<shared_ptr<class Meal>> all_meals;
    vector<shared_ptr<class DiningHall>> all_dining_halls;

    static Storage& instance() {
        if (!_instance)
            _instance = unique_ptr<Storage>(new Storage());
        return *_instance;
    }
};
class DataLoader {
public:
    static void loadStudentsFromCSV(const string& filename) {
        ifstream file(filename);
        if (!file) {
            Logger::log(LogLevel::ERROR, "Cannot open CSV: " + filename);
            return;
        }
        
        string line;
        getline(file, line); 
        
        int count = 0;
        while (getline(file, line)) {
            vector<string> tokens;
            string token;
            stringstream ss(line);
            
    
            while (getline(ss, token, ',')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 7) {
                createStudentFromTokens(tokens);
                count++;
            }
        }
        
        file.close();
        Logger::log(LogLevel::INFO, "Loaded " + to_string(count) + " students from CSV");
    }
    
private:
    static void createStudentFromTokens(const vector<string>& tokens) {
        
        auto trim = [](string& s) {
            s.erase(0, s.find_first_not_of(" \t\""));
            s.erase(s.find_last_not_of(" \t\"") + 1);
        };
        
        vector<string> cleaned = tokens;
        for (auto& token : cleaned) trim(token);
        
        try {
            auto student = make_shared<Student>(
                cleaned[2], 
                cleaned[3],
                "",         
                cleaned[1], 
                cleaned[5], 
                cleaned[6]  
            );
            
            student->setHashedPassword(cleaned[4]);
            student->set_balance(0.0); 
            student->set_is_active(true);
            
            Storage::instance().students.push_back(student);
        } catch (const exception& e) {
            Logger::log(LogLevel::ERROR, "Error creating student from CSV data: " + string(e.what()));
        }
    }
};

class JsonManager {
    public:
   
    static bool saveTransactions(const string& filename) {
        json j = json::array();
        for (const auto& student : Storage::instance().students) {
            for (const auto& transaction : student->getTransactions()) {
                j.push_back({
                    {"student_id", student->get_student_id()},
                    {"transaction_id", transaction.get_transaction_id()},
                    {"amount", transaction.get_amount()},
                    {"type", static_cast<int>(transaction.get_type())},
                    {"status", static_cast<int>(transaction.get_status())},
                    {"tracking_code", transaction.get_tracking_code()},
                    {"created_at", transaction.get_created_at()}
                });
            }
        }
        return saveToFile(j, filename);
    }

    static bool loadTransactions(const string& filename) {
        if (!fs::exists(filename)) {
            return false;
        }

        try {
            json j = loadFromFile(filename);
            
            for (const auto& item : j) {
                string student_id = item["student_id"].get<string>();
                
             
                for (auto& student : Storage::instance().students) {
                    if (student->get_student_id() == student_id) {
                        Transaction transaction(
                            item["amount"].get<float>(),
                            static_cast<TransactionType>(item["type"].get<int>()),
                            static_cast<TransactionStatus>(item["status"].get<int>()),
                            item["tracking_code"].get<string>()
                        );
                        student->addTransaction(transaction);
                        break;
                    }
                }
            }
            return true;
        } catch (const exception& e) {
            cout << "Error loading transactions json: " << e.what() << endl;
            return false;
        }
    }

          static bool saveStudents(const string &filename){
            json j;
            for(const auto& student : Storage::instance().students){
                j.push_back({
                    {"user_id", student->get_user_id()},
                    {"student_id", student->get_student_id()},
                    {"name", student->get_name()},
                    {"last_name", student->get_last_name()},
                    {"hashed_password", student->get_hashed_password()},
                    {"email", student->get_email()},
                    {"phone", student->get_phone()},
                    {"balance", student->get_balance()},
                    {"is_active", student->get_is_active()}
                });

            }
            return saveToFile(j , filename);
        }  

        static bool loadStudents(const string&filename){
            if(!fs::exists(filename)){
                return false;
            }

        try {
            json j = loadFromFile(filename);
            Storage::instance().students.clear();

            for(const auto& item : j){
                auto student = make_shared<Student>(
                    item["name"].get<string>(),
                    item["last_name"].get<string>(),
                    "",
                    item["student_id"].get<string>(),
                    item["email"].get<string>(),
                    item["phone"].get<string>()
                );
                student->set_user_id(item["user_id"].get<int>());
                student->setHashedPassword(item["hashed_password"].get<string>());
                student->set_balance(item["balance"].get<float>());
                student->set_is_active(item["is_active"].get<bool>());

                Storage::instance().students.push_back(student);

            }
            Logger::log(LogLevel::INFO, "loaded" + to_string(j.size()) + " students from " + filename);
            return true;
        }
        catch(const exception& e) {
            Logger::log(LogLevel::ERROR , "Error loading students from JSON: " + string(e.what()));
            return false;
        }
    }
        static bool saveMeals(const string& filename){
            json j = json::array();
            for(const auto& meal : Storage::instance().all_meals){
                j.push_back({
                    {"meal_id", meal->get_meal_id()},
                    {"name", meal->get_name()},
                    {"price", meal->get_price()},
                    {"type", static_cast<int>(meal->get_type())},
                    {"is_active", meal->get_is_active()}

                });
            }  
            return saveToFile(j, filename);    
         }

         static bool loadMeals(const string& filename){
            if(!fs::exists(filename)){
                return false;
            }
        
        try {
            json j = loadFromFile(filename);
            Storage::instance().all_meals.clear();

            for(const auto& item : j){
                auto meal = make_shared<Meal>(
                     item["name"].get<string>(),
                     item["price"].get<float>(),
                     static_cast<MealType>(item["type"].get<int>())
            );

                if(item["is_active"].get<bool>()){
                    meal->activate();    
                }
                else{
                    meal->deactivate();
                }
                Storage::instance().all_meals.push_back(meal);
            }
            return true;
        }
        catch(const exception& e) {
            cout << "error loading json: " << e.what() << endl;
            return false;
        }
    }
        static bool saveAdmin(const string& filename, shared_ptr<Admin> admin) {
            json j;
            j["user_id"] = admin->get_user_id();
            j["name"] = admin->get_name();
            j["last_name"] = admin->get_last_name();
            j["hashed_password"] = admin->getHashedPassword();
            return saveToFile(j, filename);
}

    private:
        
        static bool saveToFile(const json& j, const string& filename) {
            ofstream file(filename);
            if (!file.is_open()) return false;
        
            file << j.dump(4); 
            file.close();
            return true;
    }
    
    static json loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) throw runtime_error("Cannot open file: " + filename);
        
        json j = json::parse(file);
        file.close();
        return j;
    }
         

};

unique_ptr<Storage> Storage::_instance = nullptr;

class SessionBase {
protected:
    time_t _createdAt;
    time_t _lastLoginTime;
    SessionStatus _status;

public:
    SessionBase() : _createdAt(time(nullptr)), _lastLoginTime(time(nullptr)), _status(SessionStatus::ANONYMOUS) {}

    virtual void load_session() = 0;
    virtual void save_session() = 0;
    virtual void login(const string& username, const string& password) = 0;
    virtual void logout() = 0;

    time_t get_created_at() const {
        return _createdAt;
    }

    time_t get_last_login_time() const {
        return _lastLoginTime;
    }

    SessionStatus get_status() const {
        return _status;
    }

    void set_status(SessionStatus status) {
        _status = status;
    }
};

namespace StudentSession {

class SessionManager : public SessionBase {
private:
    static unique_ptr<SessionManager> _instance;

    shared_ptr<Student> _currentStudent = nullptr;
    shared_ptr<ShoppingCart> _shopping_cart = nullptr;

    SessionManager() = default;

public:
    static SessionManager& instance() {
        if (!_instance)
            _instance = unique_ptr<SessionManager>(new SessionManager());
        return *_instance;
    }

   void load_session() override {
    try {
        auto student = currentStudent();
        if (student) {
            auto path = ConfigPaths::instance().d_student_sessions / (to_string(student->get_user_id()) + ".json");
            if (fs::exists(path)) {
                ifstream file(path); 
                json j = json::parse(file);
            
            }
        }
    } catch (const exception& e) {
        Logger::log(LogLevel::ERROR, "Failed to load student session: " + string(e.what()));
    }
}

void save_session() override {
    try {
        auto student = currentStudent();
        if (student) {
            auto path = ConfigPaths::instance().d_student_sessions / (to_string(student->get_user_id()) + ".json");
            json j;
           
            ofstream file(path);
            file << j.dump(4);
        }
    } catch (const exception& e) {
        Logger::log(LogLevel::ERROR, "Failed to save student session: " + string(e.what()));
    }
}
        void login(const string& username, const string& password) override {
        for(const auto& student : Storage::instance().students){

            if(student->get_student_id() == username && 
               (student->checkPassword(password) || password == student->get_hashed_password())){
                _currentStudent = student;
                _status = SessionStatus::AUTHENTICATED;
                _lastLoginTime = time(nullptr);
                _shopping_cart = make_shared<ShoppingCart>();
                Logger::log(LogLevel::INFO , "student" + username + "logged in successfuly");
                cout << "login successful! " << endl;
                return;
               }
        }
        Logger::log(LogLevel::WARNING , "Failed login attempt for student ID: " + username);
        cout << "Invalid credentials!! " << endl;
    }
    void logout() override {
        if(_currentStudent){
            Logger::log(LogLevel::INFO , "Student" +  _currentStudent->get_student_id() + "logged out");
        }
        _currentStudent = nullptr;
        _shopping_cart = nullptr;
        _status = SessionStatus::ANONYMOUS;
        cout << "logged out successfuly!" << endl;
    }

    shared_ptr<Student> currentStudent() const {
        return _currentStudent;
    }

    shared_ptr<ShoppingCart> shoppingCart() const {
        return _shopping_cart;
    }

    void set_current_student(shared_ptr<Student> s) {
        _currentStudent = s;
    }

    void set_shopping_cart(shared_ptr<ShoppingCart> cart) {
        _shopping_cart = cart;
    }
};

unique_ptr<SessionManager> SessionManager::_instance = nullptr;

}

namespace AdminSession {

class SessionManager : public SessionBase {
private:
    static unique_ptr<SessionManager> _instance;

    shared_ptr<Admin> _currentAdmin = nullptr;

    SessionManager() = default;

public:
    static SessionManager& instance() {
        if (!_instance)
            _instance = unique_ptr<SessionManager>(new SessionManager());
        return *_instance;
    }

    void load_session() override {
        try {
            auto path = ConfigPaths::instance().d_admin_sessions / "admin_session.json";
            if (fs::exists(path)) {
                std::ifstream file(path);
                json j = json::parse(file);
              
            }
        } catch (const std::exception& e) {
            Logger::log(LogLevel::ERROR, "Failed to load admin session: " + std::string(e.what()));
        }
    }

    void save_session() override {
        try {
            auto path = ConfigPaths::instance().d_admin_sessions / "admin_session.json";
            json j;
            
            std::ofstream file(path);
            file << j.dump(4);
        } catch (const std::exception& e) {
            Logger::log(LogLevel::ERROR, "Failed to save admin session: " + std::string(e.what()));
        }
    }

    void login(const string& username, const string& password) override {
        if(username == "admin" && password == "admin123"){
            _currentAdmin = make_shared<Admin>("system", "Admin", password);
            _status = SessionStatus::AUTHENTICATED;
            _lastLoginTime = time(nullptr);
            cout << "Admin login successful" << endl;
        }
        else {
            cout << "Invalid admin credentials!" << endl;
        }
    }
    void logout() override {
        _currentAdmin = nullptr ;
        _status = SessionStatus::ANONYMOUS;
        cout << "Admin logout successfuly! " << endl;
    }

    shared_ptr<Admin> currentAdmin() const {
        return _currentAdmin;
    }

    void setCurrentAdmin(shared_ptr<Admin> a) {
        _currentAdmin = a;
    }
};

unique_ptr<SessionManager> SessionManager::_instance = nullptr;

}

class AdminPanel {
    private:
        AdminSession::SessionManager& session;

    public:
        AdminPanel() : session(AdminSession::SessionManager::instance()){}
        
        void show_menu(){
            int choice;
            do{
                cout << "\n --- Admin Panel --- \n";
                cout << "1. View Meals\n";
                cout << "2. Add Meal\n";
                cout << "3. Remove Meal\n";
                cout << "4. View Dining Halls\n";
                cout << "5. Add Dining Hall\n";
                cout << "6. Remove Dining Hall\n";
                cout << "0. Exit\n";
                cout << " Enter choice: ";
                cin >> choice;
                handle_choice(choice);
            }while (choice != 0);
        }

        void handle_choice(int choice){
            switch(choice){
                case 1: 
                    viewMeals(); 
                    break;
                case 2: 
                    addMeal();
                    break;
                case 3: 
                    removeMeal();
                    break;
                case 4:
                    viewDiningHalls();
                    break;
                case 5:
                    addDiningHall(); 
                    break;
                case 6:
                    removeDiningHall();
                    break;
                case 0:
                    cout << "Exiting Admin Panel...\n";
                    break;
                default:
                    cout << "Invalid choice.\n" ;
                    break;                           

            }
        }

        void viewMeals(){
            for(auto& m: Storage::instance().all_meals){
                m->print();
            }
}

        void addMeal(){
            string name;
            float price;
            int type;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter price: ";
            cin >> price;
            cout << "Enter type(0 = Breakfast , 1 = lunch , 2 = dinner): ";
            cin >> type;
            Storage::instance().all_meals.push_back(make_shared<Meal>(name ,price , static_cast<MealType>(type)));
            Logger::log(LogLevel::INFO , "Admin addedd new meal: " + name);
            cout << "Meal added successfully!\n";

            
        }
        void viewDiningHalls() {
         for (const auto& hall : Storage::instance().all_dining_halls) {
            hall->print();
        }
    }

        void removeMeal(){
            int id;
            cout << "Enter Meal ID to remove: ";
            cin >> id;
            auto& meals = Storage::instance().all_meals;
            auto it = remove_if(meals.begin(), meals.end(), [id](auto& m) { 
            return m->get_meal_id() == id; 
    });
    
    if(it != meals.end()) {
        meals.erase(it, meals.end());
        Logger::log(LogLevel::INFO, "Admin removed meal with ID: " + to_string(id));
        cout << "Meal removed!\n";
    } else {
        Logger::log(LogLevel::WARNING, "Admin attempted to remove non-existent meal with ID: " + to_string(id));
        cout << "Meal not found!\n";
            
        } 
    }

        void addDiningHall(){
            string name ,address;
            int capacity;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter address: ";
            cin >> address;
            cout << "Enter capacity: ";
            cin >> capacity;
            Storage::instance().all_dining_halls.push_back(make_shared<DiningHall>(name , address , capacity));
            cout << "Dining hall added successfully!\n";
        }
        void removeDiningHall(){
            int id;
            cout << "Enter Hall ID to remove: ";
            cin >> id;
            auto& halls = Storage::instance().all_dining_halls;
            halls.erase(remove_if(halls.begin(), halls.end(),
                                 [id](auto &h){return h->get_hall_id() == id;}),
                                halls.end());
            cout << "Dining hall removed successfully!\n";
        }


    };




class Panel {
private:
    StudentSession::SessionManager& session;

public:
    Panel() : session(StudentSession::SessionManager::instance()){}
    void action(int choice) {
        switch (choice) {
            case 1:
                showStudentInfo();
                break;
            case 2:
                checkBalance();
                break;
            case 3:
                viewReservations();
                break;
            case 4:
                viewShoppingCart();
                break;
            case 5:
                addToShoppingCart();
                break;
            case 6:
                removeShoppingCartItem();
                break;
            case 7:
                confirmShoppingCart();
                
                break;
            case 8:
                increaseBalance();
                break;
            case 9:
                viewRecentTransactions();
                break;
            case 10: {
                int rid;
                cout << "Enter Reservation ID: ";
                cin >> rid;

                if(session.currentStudent()){
                    session.currentStudent()->cancel_reservation(rid);
                }
                break;
            }
            case 0:
                exit();
                break;
            default:
                cout << "Invalid choice. Please try again" << endl;
        }
    }
    void confirmShoppingCart(){
        cout << "Confirming shopping cart..." << endl;
        session.shoppingCart()->confirm();
    }
    void viewRecentTransactions(){
        if(auto student = session.currentStudent()){
            const auto& text = student->getTransactions();
            if(text.empty()){
                cout << "No transactions found.\n";
                return;
            }
            cout << "--- Recent Transactions ---\n";
            for(const auto& t : text){
                t.print();
                cout << "---------------------------\n";
            }
        }
    }

    void show_menu() {
        int choice;
        do {
            cout << "--- Student Panel Menu --- \n";
            cout << "1. Show Student Info\n";
            cout << "2. Check Balance\n";
            cout << "3. View Reservations\n";
            cout << "4. View Shopping Cart\n";
            cout << "5. Add To Shopping Cart\n";
            cout << "6. Remove Shopping Cart Item\n";
            cout << "7. Confirm Shopping Cart\n";
            cout << "8. Increase Balance\n";
            cout << "9. View Recent Transactions\n";
            cout << "10. Cancel Reservations\n";
            cout << "0. Exit\n";
            cout << "-------------------------------------\n";
            cout << "Enter your choice: ";
            cin >> choice;
            action(choice);
        } while (choice != 0);
    }

    void showStudentInfo() {
        if(auto student = session.currentStudent()){
            student->print();
        }
            
    }

    void checkBalance() {
        if(auto student = session.currentStudent()){
            cout << "Balance: " << session.currentStudent()->get_balance() << " toman\n";
        }
        
    }

    void viewReservations() {
        for (const auto& r : session.currentStudent()->get_reservations())
            r->print();
    }

    void viewShoppingCart() {
        session.shoppingCart()->viewShoppingCartItems();
    }

    void addToShoppingCart() {
    int meal_id;
    cout << "Enter Meal ID: ";
    cin >> meal_id;

    shared_ptr<Meal> selected = nullptr;
    for (auto& m : Storage::instance().all_meals) {
        if (m->get_meal_id() == meal_id) {
            selected = m;
            break;
        }
    }
    if (!selected) {
        cout << "Did not find food" << endl;
        return;
    }

    auto& halls = Storage::instance().all_dining_halls;
    if (halls.empty()) {
        cout << "No dining hall found." << endl;
        return;
    }

    auto dininghallPtr = halls[0];
    auto studentPtr = session.currentStudent();
    
    auto reservation = make_shared<Reservation>(studentPtr , selected , dininghallPtr);
    reservation->set_status(RStatus::NOT_PAID);
    session.shoppingCart()->addReservation(reservation);
}


    void removeShoppingCartItem() {
        int rid;
        cout << "Enter ID: ";
        cin >> rid;
        session.shoppingCart()->removeReservation(rid);
    }

    void increaseBalance() {
        float amount;
        cout << "Deposit amount: ";
        cin >> amount;
        session.currentStudent()->set_balance(session.currentStudent()->get_balance() + amount);
        cout << "Deposit increased." << endl;
    }

    void exit() {
        cout << "Exiting panel..." << endl;
        std::exit(0);
    }
};

void Reservation::print() const {
    cout << "Reservation ID: " << reservation_id << "\nStudent: " << student->get_name()
         << "\nMeal: " << meal->get_name() << "\nDining Hall: " << dining_hall->get_name() << endl;
    cout << "Status: ";
    switch (status) {
        case RStatus::NOT_PAID:
            cout << "Pending";
            break;
        case RStatus::CANCELLED:
            cout << "Cancelled";
            break;
        case RStatus::SUCCESS:
            cout << "Confirmed";
            break;
    }
    cout << endl;
}


int main() {

    
    fs::create_directories(ConfigPaths::instance().d_config);
    fs::create_directories(ConfigPaths::instance().d_foodservice);
    fs::create_directories(ConfigPaths::instance().d_sessions);
    fs::create_directories(ConfigPaths::instance().d_student_sessions);
    fs::create_directories(ConfigPaths::instance().d_admin_sessions);
    fs::create_directories(ConfigPaths::instance().d_logs);

    Logger::init((ConfigPaths::instance().d_logs / "system.log").string());
    Logger::log(LogLevel::INFO, "Application started");

    try{
    auto& storage = Storage::instance();


    if (!fs::exists(ConfigPaths::instance().c_students)) {
    Logger::log(LogLevel::ERROR, "CSV file not found at: " + ConfigPaths::instance().c_students.string());
} else {
    DataLoader::loadStudentsFromCSV(ConfigPaths::instance().c_students.string());
}
    JsonManager::loadMeals(ConfigPaths::instance().j_meals.string());
    JsonManager::loadTransactions(ConfigPaths::instance().t_student_transactions.string());

    
    if(storage.students.empty()) {
            Logger::log(LogLevel::WARNING, "No students found in CSV, creating default student");
            auto student = make_shared<Student>("Ali", "Mohammadi", "password123", "9821001", "ali@university.com", "09123456789");
            student->set_balance(100.0);
            student->set_password("password123");
            storage.students.push_back(student);
        }

    if(storage.all_meals.empty()) {
        storage.all_meals.push_back(make_shared<Meal>("Breakfast Combo", 15.0, MealType::BREAKFAST));
        storage.all_meals.push_back(make_shared<Meal>("Lunch Special", 20.0, MealType::LUNCH));
        storage.all_meals.push_back(make_shared<Meal>("Dinner Package", 25.0, MealType::DINNER));
    }

    if(storage.all_dining_halls.empty()) {
        storage.all_dining_halls.push_back(make_shared<DiningHall>("Main Dining Hall", "Central Campus", 200));
        storage.all_dining_halls.push_back(make_shared<DiningHall>("North Dining Hall", "North Campus", 150));
    }
    
    bool adminExists = false;

    if (!adminExists) {
        cout << "No admin found. Creating default admin (username: admin, password: admin123)\n";
        auto admin = make_shared<Admin>("System", "Admin", "admin123");
    
        JsonManager::saveAdmin(ConfigPaths::instance().j_admin_config.string(), admin);
}

    int roleChoice;
    cout << "=== Welcome to Feeding Reservation System ===\n";
    cout << "1. Login as Student\n";
    cout << "2. Login as Admin\n";
    cout << "Enter choice: ";
    cin >> roleChoice;

    if(roleChoice == 1) {
        auto& session = StudentSession::SessionManager::instance();
        string username, password;
        cout << "\n=== Student Login ===\n";
        cout << "Student ID: "; cin >> username;
        cout << "Password: "; cin >> password;

        session.login(username, password);

        if(session.get_status() == SessionStatus::AUTHENTICATED){
            Panel panel;
            panel.show_menu();
            JsonManager::saveStudents(ConfigPaths::instance().j_students.string());
            JsonManager::saveMeals(ConfigPaths::instance().j_meals.string());
            JsonManager::saveTransactions(ConfigPaths::instance().t_student_transactions.string());
        }
        else{
            cout << "Login failed. Exiting...\n";
        }
    }
    else if(roleChoice == 2) {
        auto& session = AdminSession::SessionManager::instance();

        
        if(!session.currentAdmin()){
            cout << "No admin found. Creating default admin (username: admin, password: admin123)\n";
        }

        string username, password;
        cout << "\n=== Admin Login ===\n";
        cout << "Username: "; cin >> username;
        cout << "Password: "; cin >> password;

        session.login(username, password);

        if(session.get_status() == SessionStatus::AUTHENTICATED){
            AdminPanel adminPanel;
            adminPanel.show_menu();
            JsonManager::saveMeals("meals.json");
            JsonManager::saveTransactions("transactions.json");
        }
        else {
            cout << "Admin login failed. Exiting...\n";
        }
    }
    }
    catch(const exception& e){
        Logger::log(LogLevel::ERROR , "unhand exception: " + string(e.what()));
    }

    Logger::close();
    return 0;
}
