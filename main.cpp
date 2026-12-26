
#include <bits/stdc++.h>
using namespace std;

struct Patient {
    string name;
    int age;
    string gender;
    string slot;
    int token;
};

string doctorEmail = "";
string doctorPassword = "";
bool doctorLoggedIn = false;

bool shiftOpen = false;
int shiftStartMin = 14 * 60; // 2:00 PM
int shiftEndMin = 18 * 60;   // 6:00 PM
int slotDuration = 15;
int bookedCount = 0;

vector<Patient> patientQueue;

string formatTime(int totalMinutes) {
    int h = totalMinutes / 60;
    int m = totalMinutes % 60;
    string ampm = (h >= 12) ? "PM" : "AM";
    int h12 = h % 12;
    if (h12 == 0) h12 = 12;
    string mm = (m < 10 ? "0" : "") + to_string(m);
    return to_string(h12) + ":" + mm + " " + ampm;
}

int inputTime(string label) {
    int hour, minute;
    string ampm;
    cout << label << " (example: 2 00 PM): ";
    cin >> hour >> minute >> ampm;
    if ((ampm == "PM" || ampm == "pm") && hour != 12) hour += 12;
    if ((ampm == "AM" || ampm == "am") && hour == 12) hour = 0;
    return hour * 60 + minute;
}

void saveData() {
    ofstream file("clinic_data.txt");
    file << doctorEmail << "\n";
    file << doctorPassword << "\n";
    file << doctorLoggedIn << "\n";
    file << shiftOpen << " " << shiftStartMin << " " << shiftEndMin
         << " " << slotDuration << " " << bookedCount << "\n";
    file << patientQueue.size() << "\n";
    for (auto &p : patientQueue) {
        file << p.name << "|" << p.age << "|" << p.gender
             << "|" << p.slot << "|" << p.token << "\n";
    }
}

void loadData() {
    ifstream file("clinic_data.txt");
    if (!file) return;

    getline(file, doctorEmail);
    getline(file, doctorPassword);
    file >> doctorLoggedIn;
    file >> shiftOpen >> shiftStartMin >> shiftEndMin >> slotDuration >> bookedCount;

    int count;
    file >> count;
    file.ignore();

    patientQueue.clear();
    for (int i = 0; i < count; i++) {
        string line;
        getline(file, line);
        stringstream ss(line);
        Patient p;
        string ageText, tokenText;
        getline(ss, p.name, '|');
        getline(ss, ageText, '|');
        getline(ss, p.gender, '|');
        getline(ss, p.slot, '|');
        getline(ss, tokenText, '|');
        p.age = stoi(ageText);
        p.token = stoi(tokenText);
        patientQueue.push_back(p);
    }
}

int totalSlots() {
    return (shiftEndMin - shiftStartMin) / slotDuration;
}

void showQueue() {
    if (patientQueue.empty()) {
        cout << "\nThere are no patients in the queue yet.\n";
        return;
    }
    cout << "\n--- Patient Queue ---\n";
    for (int i = 0; i < (int)patientQueue.size(); i++) {
        Patient &p = patientQueue[i];
        cout << i + 1 << ". " << p.name << " | " << p.gender
             << " | Age " << p.age << " | " << p.slot
             << " | Token " << p.token << "\n";
    }
}

void doctorQueuePage() {
    while (true) {
        cout << "\n===== Patient Queue =====\n";
        cout << "Shift: " << formatTime(shiftStartMin)
             << " to " << formatTime(shiftEndMin) << "\n";
        showQueue();

        if (patientQueue.empty()) {
            cout << "\nPress 0 to go back: ";
            int choice;
            cin >> choice;
            return;
        }

        cout << "\nSelect a patient number to open Skip / Done options";
        cout << "\nPress 0 to go back";
        cout << "\nEnter choice: ";
        int choice;
        cin >> choice;

        if (choice == 0) return;
        if (choice < 1 || choice > (int)patientQueue.size()) {
            cout << "Invalid choice.\n";
            continue;
        }

        int index = choice - 1;
        cout << "\nSelected: " << patientQueue[index].name << "\n";
        cout << "1. Skip\n";
        cout << "2. Done\n";
        cout << "0. Cancel\n";
        cout << "Enter choice: ";
        int action;
        cin >> action;

        if (action == 1 || action == 2) {
            cout << patientQueue[index].name
                 << (action == 1 ? " has been skipped.\n" : " treatment is done.\n");
            patientQueue.erase(patientQueue.begin() + index);
            saveData();
        }
    }
}

void doctorTimingsPage() {
    while (true) {
        cout << "\n===== Doctor Timings =====\n";
        cout << "Welcome, " << doctorEmail << "\n";
        if (shiftOpen) {
            cout << "Shift is open: " << formatTime(shiftStartMin)
                 << " to " << formatTime(shiftEndMin)
                 << " | Total " << totalSlots() << " slots\n";
        } else {
            cout << "No shift is currently open.\n";
        }

        cout << "\n1. Open Timings for Patients\n";
        cout << "2. View Queue\n";
        cout << "3. Close Shift\n";
        cout << "4. Logout\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            int start = inputTime("Shift Start Time");
            int end = inputTime("Shift End Time");
            cout << "Time per patient in minutes (10/15/20/30): ";
            int duration;
            cin >> duration;

            if (end <= start || duration <= 0) {
                cout << "Invalid timings. End time must be later than start time.\n";
                continue;
            }

            bool sameShift = shiftOpen && shiftStartMin == start &&
                             shiftEndMin == end && slotDuration == duration;
            shiftStartMin = start;
            shiftEndMin = end;
            slotDuration = duration;
            shiftOpen = true;
            if (!sameShift) {
                bookedCount = 0;
                patientQueue.clear();
            }
            saveData();
            cout << "\nShift opened successfully. Total " << totalSlots() << " slots created.\n";
            doctorQueuePage();
        }
        else if (choice == 2) {
            doctorQueuePage();
        }
        else if (choice == 3) {
            shiftOpen = false;
            bookedCount = 0;
            patientQueue.clear();
            saveData();
            cout << "The shift has been closed.\n";
        }
        else if (choice == 4) {
            doctorLoggedIn = false;
            saveData();
            return;
        }
        else if (choice == 0) {
            return;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

void doctorPage() {
    if (doctorLoggedIn) {
        doctorTimingsPage();
        return;
    }

    cout << "\n===== Doctor Login =====\n";
    string email, password;
    cout << "Email Address: ";
    cin >> email;
    cout << "Password: ";
    cin >> password;

    if (doctorEmail.empty()) {
        doctorEmail = email;
        doctorPassword = password;
        cout << "Doctor account created successfully.\n";
    } else if (email != doctorEmail || password != doctorPassword) {
        cout << "Incorrect email or password.\n";
        return;
    }

    doctorLoggedIn = true;
    saveData();
    doctorTimingsPage();
}

void admitFormPage() {
    cout << "\n===== Patient Details =====\n";
    Patient p;

    cout << "Full Name: ";
    cin.ignore();
    getline(cin, p.name);

    cout << "Age: ";
    cin >> p.age;

    cout << "Gender (Male/Female/Other): ";
    cin >> p.gender;

    if (p.name.empty() || p.age <= 0 || p.gender.empty()) {
        cout << "Please fill in your name, age, and gender.\n";
        return;
    }
    if (bookedCount >= totalSlots()) {
        cout << "Sorry, all slots for today are fully booked.\n";
        return;
    }

    int slotMinutes = shiftStartMin + bookedCount * slotDuration;
    p.slot = formatTime(slotMinutes);
    p.token = bookedCount + 1;

    patientQueue.push_back(p);
    bookedCount++;
    saveData();

    cout << "\nAppointment booked successfully.\n";
    cout << "Token: " << p.token << " | Your time: " << p.slot << "\n";
}

void patientQueuePage() {
    while (true) {
        cout << "\n===== " << doctorEmail << " =====\n";
        cout << "Timings: " << formatTime(shiftStartMin)
             << " to " << formatTime(shiftEndMin)
             << " | Available slots: " << totalSlots() - bookedCount << "\n";
        showQueue();

        cout << "\n1. Book Appointment\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) admitFormPage();
        else if (choice == 0) return;
        else cout << "Invalid choice.\n";
    }
}

void patientPage() {
    cout << "\n===== Choose a Doctor =====\n";
    if (doctorEmail.empty() || !shiftOpen) {
        cout << "No doctor is available at the moment.\n";
        return;
    }

    cout << "1. " << doctorEmail << "\n";
    cout << "   Timings: " << formatTime(shiftStartMin)
         << " to " << formatTime(shiftEndMin) << "\n";
    cout << "0. Back\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;
    if (choice == 1) patientQueuePage();
}

int main() {
    loadData();

    while (true) {
        cout << "\n===== Clinic Queue App =====\n";
        cout << "Please select your role\n";
        cout << "1. Doctor\n";
        cout << "2. Patient\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) doctorPage();
        else if (choice == 2) patientPage();
        else if (choice == 0) break;
        else cout << "Invalid choice.\n";
    }
    return 0;
}