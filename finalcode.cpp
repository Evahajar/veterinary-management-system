#include <iostream>
#include <string>
#include <vector>
#include <fstream> // for file handling (reading/writing files)
#include <sstream> //for parsing strings into other types (used in file loading)
#include <regex>  // Regular expressions for input validation

using namespace std;

// Enum for appointment status
enum class Status { Scheduled, Completed, Cancelled }; //enum represent fixed set of constants

string statusToString(Status status) {
    switch (status) {
        case Status::Scheduled: return "Scheduled";
        case Status::Completed: return "Completed";
        case Status::Cancelled: return "Cancelled";
    }
    return "";
}

Status stringToStatus(const string& str) {
    if (str == "Scheduled") return Status::Scheduled;
    if (str == "Completed") return Status::Completed;
    if (str == "Cancelled") return Status::Cancelled;
    return Status::Scheduled;
}

// Enum for user roles
enum class Role { Admin, Veterinarian, Staff };

class Appointment {
private:
    string date;
    string time;
    string petName;
    string ownerName;
    Status status;

public: //constructor initializes an appointment
    Appointment(string date, string time, string petName, string ownerName, Status status = Status::Scheduled)
        : date(date), time(time), petName(petName), ownerName(ownerName), status(status) {}

    void display() const {  //show appointment details
        cout << "Appointment - Date: " << date << ", Time: " << time
             << ", Pet: " << petName << ", Owner: " << ownerName
             << ", Status: " << statusToString(status) << endl;
    }

    void updateStatus(Status newStatus) {  //changes the status of appointment
        status = newStatus;
    }

    string getPetName() const { return petName; }
    string getOwnerName() const { return ownerName; }

    void saveToFile(ofstream& outFile) const { //writes appt data to a file
        outFile << date << "," << time << "," << petName << "," << ownerName << "," << statusToString(status) << endl;
    }

    static Appointment loadFromFile(const string& line) { //read appt data from a file
        stringstream ss(line);
        string date, time, petName, ownerName, statusStr;
        getline(ss, date, ',');
        getline(ss, time, ',');
        getline(ss, petName, ',');
        getline(ss, ownerName, ',');
        getline(ss, statusStr, ',');
        return Appointment(date, time, petName, ownerName, stringToStatus(statusStr)); //object
    }
};

class Pet {
private:
    string name;
    string breed;
    int age;
    string medicalHistory;
    bool vaccinated;
    vector<Appointment> history;

public:
    Pet(string name, string breed, int age, string medicalHistory, bool vaccinated)
        : name(name), breed(breed), age(age), medicalHistory(medicalHistory), vaccinated(vaccinated) {}

    string getName() const { return name; }
    string getBreed() const { return breed; }
int getAge() const { return age; }
bool isVaccinated() const { return vaccinated; }
string getMedicalHistory() const { return medicalHistory; }

    void addAppointment(const Appointment& app) { history.push_back(app); }
    void updateMedicalHistory(const string& newHistory) { medicalHistory = newHistory; }

    void display() const {
        cout << "Name: " << name << ", Breed: " << breed << ", Age: " << age
             << ", Vaccinated: " << (vaccinated ? "Yes" : "No") << ", Medical History: " << medicalHistory << endl;
        for (const auto& app : history) app.display();
    }

    void saveToFile(ofstream& outFile) const {
        outFile << name << "," << breed << "," << age << "," << medicalHistory << "," << vaccinated << endl;
    }

    static Pet loadFromFile(const string& line) { //it can be called without creating an instance of the Pet class.
        stringstream ss(line); //split lines
        string name, breed, ageStr, history, vaccinatedStr;
        getline(ss, name, ','); //Stringstream in-memory stream
        getline(ss, breed, ',');
        getline(ss, ageStr, ',');
        getline(ss, history, ',');
        getline(ss, vaccinatedStr, ',');
        return Pet(name, breed, stoi(ageStr), history, vaccinatedStr == "1");
    }
};

class Owner {
private:
    string name;
    string address;
    string phone;
    string email;
    vector<Pet> pets;

public:
    Owner(string name, string address, string phone, string email)
        : name(name), address(address), phone(phone), email(email) {}

    void addPet(const Pet& pet) { pets.push_back(pet); }
    string getName() const { return name; }

    void saveToFile(ofstream& outFile) const {
        outFile << name << "," << address << "," << phone << "," << email << endl;
        for (const auto& pet : pets) pet.saveToFile(outFile);
    }

    static Owner loadFromFile(const string& line) {
        stringstream ss(line);
        string name, address, phone, email;
        getline(ss, name, ',');
        getline(ss, address, ',');
        getline(ss, phone, ',');
        getline(ss, email, ',');
        return Owner(name, address, phone, email);
    }

    void display() const {
    cout << "Owner: " << name
         << ", Address: " << address
         << ", Phone: " << phone
         << ", Email: " << email << endl;

    if (pets.empty()) {
        cout << "  No pets registered for this owner.\n";
    } else {
        for (const auto& pet : pets) {
            cout << "  Pet: " << pet.getName()
                 << ", Breed: " << pet.getBreed()
                 << ", Age: " << pet.getAge()
                 << ", Vaccinated: " << (pet.isVaccinated() ? "Yes" : "No")
                 << ", Medical History: " << pet.getMedicalHistory()
                 << " (Owner: " << name << ")\n";
        }
    }
}

};

// Validation Functions
bool isValidTime(const string& time) {
    regex timeRegex("^(?:[01]?[0-9]|2[0-3]):[0-5][0-9]$");
    return regex_match(time, timeRegex);
}

bool isValidDate(const string& date) {
    regex dateRegex("^\\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12][0-9]|3[01])$");
    return regex_match(date, dateRegex);
}

bool isValidPhone(const string& phone) {
    regex phoneRegex("^\\d{10}$"); // 10 digits for phone
    return regex_match(phone, phoneRegex);
}

Role login() {
    int r;
    cout << "Login as: 1. Admin 2. Veterinarian 3. Staff\nEnter choice: ";
    cin >> r;
    return static_cast<Role>(r - 1);
}
int main() {
    vector<Pet> pets;
    vector<Owner> owners;
    vector<Appointment> appointments;
    ifstream petFileIn("pets.txt"), ownerFileIn("owners.txt"), appointmentFileIn("appointments.txt");
    string line;
    while (getline(petFileIn, line)) pets.push_back(Pet::loadFromFile(line));
    while (getline(ownerFileIn, line)) owners.push_back(Owner::loadFromFile(line));
    while (getline(appointmentFileIn, line)) appointments.push_back(Appointment::loadFromFile(line));

    Role currentUser = login();
    int choice;
    do {
        cout << "\nVeterinary Management System\n";
        cout << "1. Add Pet\n2. Remove Pet\n3. Add Owner\n4. Remove Owner\n5. Schedule Appointment\n6. Display All Data\n7. Update Appointment Status\n8. Update Medical History\n9. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

// Add Pet (Allowed for Admin and Staff)
case 1: {
    if (currentUser == Role::Admin || currentUser == Role::Staff) {
        string ownerName;
        cin.ignore();
        cout << "Enter pet owner's name to link pet: ";
        getline(cin, ownerName);

        bool ownerFound = false;
        for (auto& owner : owners) {
            if (owner.getName() == ownerName) {
                ownerFound = true;
                break;
            }
        }

        if (!ownerFound) {
            cout << "Owner not found. Please add the owner first.\n";
            break;
        }

        // Input pet details
        string name, breed, medHist;
        int age;
        char vaccinatedChar;
        bool vaccinated;
        cout << "Enter pet name: ";
        getline(cin, name);
        cout << "Enter breed: ";
        getline(cin, breed);
        cout << "Enter age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter medical history: ";
        getline(cin, medHist);
        cout << "Vaccinated (Y/N): ";
        cin >> vaccinatedChar;
        vaccinated = (vaccinatedChar == 'Y' || vaccinatedChar == 'y');

        Pet newPet(name, breed, age, medHist, vaccinated);
        pets.push_back(newPet);

        for (auto& owner : owners) {
            if (owner.getName() == ownerName) {
                owner.addPet(newPet);
                break;
            }
        }
        cout << "Pet added and linked to owner.\n";
    } else {
        cout << "Only Admin or Staff can add pets.\n";
    }
    break;
}

// Remove Pet (Allowed for Admin and Staff)
case 2: {
    if (currentUser == Role::Admin || currentUser == Role::Staff) {
        string name;
        cout << "Enter the name of the pet to remove: ";
        cin.ignore();
        getline(cin, name);

        auto it = remove_if(pets.begin(), pets.end(), [&](const Pet& p) {
            return p.getName() == name;
        });

        if (it != pets.end()) {
            pets.erase(it, pets.end());
            cout << "Pet record removed.\n";
        } else {
            cout << "Pet not found.\n";
        }
    } else {
        cout << "Only Admin or Staff can remove pets.\n";
    }
    break;
}

// Add Owner (Only Admin)
case 3: {
    if (currentUser == Role::Admin) {
        string name, address, phone, email;
        cout << "Enter owner name: "; cin >> name;
        cout << "Enter address: "; cin.ignore(); getline(cin, address);
        do {
            cout << "Enter phone (10 digits): "; cin >> phone;
            if (!isValidPhone(phone)) cout << "Invalid phone number! Must be 10 digits." << endl;
        } while (!isValidPhone(phone));
        cout << "Enter email: "; cin >> email;
        owners.emplace_back(name, address, phone, email);
        cout << "Owner added successfully!" << endl;
    } else {
        cout << "Only Admin can add owners." << endl;
    }
    break;
}

// Remove Owner (Only Admin)
case 4: {
    if (currentUser == Role::Admin) {
        string name;
        cout << "Enter owner name to remove: ";
        cin.ignore();
        getline(cin, name);

        auto it = remove_if(owners.begin(), owners.end(), [&](const Owner& o) {
            return o.getName() == name;
        });

        if (it != owners.end()) {
            owners.erase(it, owners.end());
            cout << "Owner removed successfully.\n";
        } else {
            cout << "Owner not found.\n";
        }
    } else {
        cout << "Only Admin can remove owners.\n";
    }
    break;
}

case 5: {  // Schedule Appointment (Allowed for Staff only)
    if (currentUser == Role::Staff) {
        string date, time, petName, ownerName;
        cin.ignore();

        while (true) {
            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);
            if (!isValidDate(date)) {
                cout << "Invalid date format. Please enter a valid date (YYYY-MM-DD).\n";
            } else break;
        }

        while (true) {
            cout << "Enter time (HH:MM): ";
            getline(cin, time);
            if (!isValidTime(time)) {
                cout << "Invalid time format. Please enter a valid time (HH:MM).\n";
            } else break;
        }

        cout << "Enter pet name: ";
        getline(cin, petName);

        cout << "Enter owner name: ";
        getline(cin, ownerName);

        bool petFound = false;
        for (const auto& pet : pets) {
            if (pet.getName() == petName) {
                petFound = true;
                break;
            }
        }

        if (!petFound) {
            cout << "Pet not found. Please check the name and try again.\n";
            break;
        }

        appointments.emplace_back(date, time, petName, ownerName);

        for (auto& pet : pets) {
            if (pet.getName() == petName) {
                pet.addAppointment(appointments.back());
                break;
            }
        }

        cout << "Appointment scheduled successfully!\n";
    } else {
        cout << "Only Staff can schedule appointments.\n";
    }
    break;
}

            case 6: {
                cout << "\n--- Owners and Their Pets ---\n";
                for (const auto& owner : owners) owner.display();

                cout << "\n--- All Appointments ---\n";
                for (const auto& app : appointments) app.display();
                break;
            }


            case 7: {
                if (currentUser == Role::Staff) {
                    string petName;
                    cout << "Enter pet name to update appointment status: "; cin >> petName;
                    for (auto& app : appointments) {
                        if (app.getPetName() == petName) {
                            cout << "Enter new status (Scheduled, Completed, Cancelled): ";
                            string statusStr;
                            cin >> statusStr;
                            app.updateStatus(stringToStatus(statusStr));
                            cout << "Appointment status updated!" << endl;
                            break;
                        }
                    }
                } else {
                    cout << "Only staff can update appointment statuses." << endl;
                }
                break;
            }

            case 8: {  // Update Medical History (Allowed for Admin and Veterinarians only)
    if (currentUser == Role::Admin || currentUser == Role::Veterinarian) {
        string petName, newHist;
        cout << "Enter pet name to update medical history: "; cin >> petName;
        cout << "Enter new medical history: "; cin.ignore(); getline(cin, newHist);
        for (auto& pet : pets) {
            if (pet.getName() == petName) {
                pet.updateMedicalHistory(newHist);
                cout << "Medical history updated!" << endl;
                break;
            }
        }
    } else {
        cout << "Only Admin or Veterinarian can update medical history.\n";
    }
    break;
}

            case 9:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 9);

    // Save all data to files
    ofstream petFileOut("pets.txt"), ownerFileOut("owners.txt"), appointmentFileOut("appointments.txt");
    for (const auto& pet : pets) pet.saveToFile(petFileOut);
    for (const auto& owner : owners) owner.saveToFile(ownerFileOut);
    for (const auto& app : appointments) app.saveToFile(appointmentFileOut);

    return 0;
}
