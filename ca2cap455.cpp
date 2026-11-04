#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Fixed-size record for binary file
struct Record {
    int stationID;
    char river[50];
    float level, dangerMark;
    char time[20];
};

class Station {
private:
    int stationID;
    string river;
    float level, dangerMark;
    string time;

public:
    static int totalStations;

    // Default constructor
    Station() : stationID(0), river(""), level(0), dangerMark(0), time("") { }

    // Parameterized constructor
    Station(int id, string r, float l, float d, string t)
        : stationID(id), river(r), level(l), dangerMark(d), time(t) { }

    // Copy constructor
    Station(const Station &s)
        : stationID(s.stationID), river(s.river), level(s.level),
          dangerMark(s.dangerMark), time(s.time) { }

    // Destructor
    ~Station() { }

    inline int getID() { return stationID; }
    friend void loadAll(Station stations[], int &count);

    // Convert object data into a fixed-size record
    Record makeRecord() {
        Record rec = {};
        rec.stationID = stationID;
        rec.level = level;
        rec.dangerMark = dangerMark;

        int i;
        for (i = 0; i < (int)river.length() && i < 49; i++)
            rec.river[i] = river[i];
        rec.river[i] = '\0';

        for (i = 0; i < (int)time.length() && i < 19; i++)
            rec.time[i] = time[i];
        rec.time[i] = '\0';

        return rec;
    }

    friend void input(Station &s);
    friend void display(Station s);
};

int Station::totalStations = 0;

void input(Station &s) {
    cout << "Enter Station ID: ";
    cin >> s.stationID;
    cout << "Enter River Name: ";
    cin >> ws;
    getline(cin, s.river);
    cout << "Enter Water Level: ";
    cin >> s.level;
    cout << "Enter Danger Mark: ";
    cin >> s.dangerMark;
    cout << "Enter Time: ";
    cin >> s.time;
}

void display(Station s) {
    cout << "\nStation ID: " << s.stationID;
    cout << "\nRiver: " << s.river;
    cout << "\nWater Level: " << s.level;
    cout << "\nDanger Mark: " << s.dangerMark;
    cout << "\nTime: " << s.time;

    if (s.level >= s.dangerMark)
        cout << "\nWARNING: Danger level reached!";
    else
        cout << "\nWater level is safe.";

    cout << "\n----------------------\n";
}

// Load saved records when the program starts
void loadAll(Station stations[], int &count) {
    fstream file("stations.dat", ios::in | ios::binary);
    Record rec;
    count = 0;

    while (file.read((char*)&rec, sizeof(rec)) && count < 100) {
        stations[count].stationID = rec.stationID;
        stations[count].river = rec.river;
        stations[count].level = rec.level;
        stations[count].dangerMark = rec.dangerMark;
        stations[count].time = rec.time;
        count++;
    }

    file.close();
    Station::totalStations = count;
}

// Find the position of a record using seekg
int findPosition(int id) {
    fstream file("stations.dat", ios::in | ios::binary);
    Record rec;
    int position = 0;

    while (true) {
        file.seekg(position * sizeof(Record), ios::beg);
        if (!file.read((char*)&rec, sizeof(rec)))
            break;

        if (rec.stationID == id) {
            file.close();
            return position;
        }
        position++;
    }

    file.close();
    return -1;
}

int main() {
    Station stations[100];
    int count = 0, choice, id, position;

    loadAll(stations, count);

    do {
        cout << "\n--- River Water Level Station Log ---";
        cout << "\n1. Add Reading";
        cout << "\n2. View All Readings";
        cout << "\n3. Search by Station ID";
        cout << "\n4. Update Reading";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (count >= 100) {
                cout << "Storage is full!";
                continue;
            }

            input(stations[count]);

            // Copy constructor
            Station copyStation(stations[count]);
            Record rec = copyStation.makeRecord();

            fstream file("stations.dat", ios::out | ios::app | ios::binary);
            file.write((char*)&rec, sizeof(rec));
            file.close();

            count++;
            Station::totalStations++;
            cout << "Reading added successfully!";
        }
        else if (choice == 2) {
            if (count == 0)
                cout << "No readings available.";

            for (int i = 0; i < count; i++)
                display(stations[i]);
        }
        else if (choice == 3) {
            cout << "Enter Station ID: ";
            cin >> id;
            position = findPosition(id);

            if (position == -1)
                cout << "Station not found!";
            else {
                fstream file("stations.dat", ios::in | ios::binary);
                Record rec;
                file.seekg(position * sizeof(Record), ios::beg);
                file.read((char*)&rec, sizeof(rec));
                file.close();

                Station s(rec.stationID, rec.river, rec.level,
                          rec.dangerMark, rec.time);
                display(s);
            }
        }
        else if (choice == 4) {
            cout << "Enter Station ID to update: ";
            cin >> id;
            position = findPosition(id);

            if (position == -1)
                cout << "Station not found!";
            else {
                fstream file("stations.dat", ios::in | ios::out | ios::binary);
                Record rec;

                file.seekg(position * sizeof(Record), ios::beg);
                file.read((char*)&rec, sizeof(rec));

                cout << "Enter new Water Level: ";
                cin >> rec.level;
                cout << "Enter new Danger Mark: ";
                cin >> rec.dangerMark;
                cout << "Enter new Time: ";
                cin >> rec.time;

                file.seekp(position * sizeof(Record), ios::beg);
                file.write((char*)&rec, sizeof(rec));
                file.close();

                cout << "Reading updated successfully!";
                loadAll(stations, count);
            }
        }
        else if (choice != 5) {
            cout << "Invalid choice!";
        }

    } while (choice != 5);

    cout << "\nTotal Readings: " << Station::totalStations;
    return 0;
}
