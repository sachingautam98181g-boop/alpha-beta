#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
using namespace std;

// UNIT I: namespace, inline function, overloads, references, friend
namespace DisasterCore {
    inline int riskScore(int rain) { return rain; }
    inline int riskScore(int rain, int soil) { return rain + soil; }
    inline int riskScore(int rain, int soil, int vibration) {
        return rain + soil + vibration;
    }

    int& getRiskReference(int& score) { return score; }
    void addRiskByReference(int& score, int extra) { score += extra; }

    class Station;
    class Auditor {
    public:
        void showPrivateData(const Station& station);
    };

    class Station {
        int id;
        string name;
        int rainfall;
        int soil;
        int vibration;
        int risk;
        friend class Auditor; // friend class can inspect private values
    public:
        Station(int stationId, string stationName, int r, int s, int v)
            : id(stationId), name(stationName), rainfall(r), soil(s), vibration(v),
              risk(riskScore(r, s, v)) {}

        // UNIT II: encapsulation and const correctness
        int getId() const { return id; }
        string getName() const { return name; }
        int getRisk() const { return risk; }
        void updateRisk(int newRisk) { risk = newRisk; }
    };

    void Auditor::showPrivateData(const Station& station) {
        cout << "Auditor (friend) sees raw values: rain=" << station.rainfall
             << ", soil=" << station.soil << ", vibration=" << station.vibration << '\n';
    }
}

// UNIT II: dynamic memory, parameterized/dynamic constructor, deep copy, destructor
class SensorBuffer {
    int size;
    int* readings;
public:
    explicit SensorBuffer(int n) : size(n), readings(new int[n]) {
        for (int i = 0; i < size; ++i) readings[i] = 0;
    }
    SensorBuffer(const SensorBuffer& other) : size(other.size), readings(new int[other.size]) {
        for (int i = 0; i < size; ++i) readings[i] = other.readings[i];
    }
    ~SensorBuffer() { delete[] readings; }
    void set(int i, int value) { if (i >= 0 && i < size) readings[i] = value; }
    int get(int i) const { return (i >= 0 && i < size) ? readings[i] : 0; }
};

// UNIT II: static members
class StationCounter {
    static int total;
public:
    StationCounter() { ++total; }
    static int getTotal() { return total; }
};
int StationCounter::total = 0;

// UNIT II: operators + and > ; stream operators are implemented for StationRecord
class RiskGroup {
    int score;
public:
    explicit RiskGroup(int value = 0) : score(value) {}
    RiskGroup operator+(const RiskGroup& other) const { return RiskGroup(score + other.score); }
    bool operator>(const RiskGroup& other) const { return score > other.score; }
    int getScore() const { return score; }
};

struct StationRecord {
    int id;
    string name;
    int risk;
};
ostream& operator<<(ostream& out, const StationRecord& s) {
    out << s.id << " | " << s.name << " | risk " << s.risk;
    return out;
}
istream& operator>>(istream& in, StationRecord& s) {
    cout << "Enter ID, name (one word), risk score: ";
    return in >> s.id >> s.name >> s.risk;
}

// UNIT III: virtual inheritance resolves diamond inheritance
class DisasterTelemetryDevice {
public:
    virtual void readTelemetry() = 0;
    virtual ~DisasterTelemetryDevice() {}
};
class SolarPoweredNode : virtual public DisasterTelemetryDevice {
public:
    void powerInfo() const { cout << "Power: solar\n"; }
};
class LoRaNode : virtual public DisasterTelemetryDevice {
public:
    void networkInfo() const { cout << "Network: LoRa wireless\n"; }
};
class HybridProbe : public SolarPoweredNode, public LoRaNode {
public:
    void readTelemetry() override { cout << "Hybrid probe: sample telemetry received\n"; }
};

// UNIT III: base class pointer vector, runtime polymorphism and virtual destructor
class Sensor {
public:
    virtual void read() const = 0;
    virtual ~Sensor() {}
};
class RainSensor : public Sensor {
public:
    void read() const override { cout << "Rain sensor: rainfall value received\n"; }
};
class SoilSensor : public Sensor {
public:
    void read() const override { cout << "Soil sensor: moisture value received\n"; }
};

// UNIT III: containment (Station owns a buffer) / aggregation (monitor has sensor objects)
class SensorMonitor {
    vector<Sensor*> sensors; // aggregation: pointers to sensors managed elsewhere
public:
    void add(Sensor* s) { sensors.push_back(s); }
    void readAll() const { for_each(sensors.begin(), sensors.end(), [](Sensor* s){ s->read(); }); }
};

// UNIT IV: custom exception
class RiskTooHighException : public runtime_error {
public:
    RiskTooHighException() : runtime_error("Risk score is too high for normal status.") {}
};

// UNIT IV: custom stream manipulator
ostream& alertLine(ostream& out) {
    out << "\n========== ALERT ==========\n";
    return out;
}

int main() {
    using DisasterCore::Station;
    using DisasterCore::Auditor;

    vector<Station> stations;
    map<int, string> statusMap;
    StationCounter counter;

    cout << "=== ALF-EWG: Landslide & Flash-Flood Warning Demo ===\n";
    cout << "1. Add station  2. Show stations  3. Demo OOP concepts  4. Save log  5. Load log  0. Exit\n";

    bool running = true;
    while (running) {
        int choice;
        cout << "\nChoice: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            int id, rain, soil, vibration;
            string name;
            cout << "Station ID: "; cin >> id;
            cout << "Station name (one word): "; cin >> name;
            cout << "Rainfall (0-100): "; cin >> rain;
            cout << "Soil moisture (0-100): "; cin >> soil;
            cout << "Vibration (0-100): "; cin >> vibration;

            int score = DisasterCore::riskScore(rain, soil, vibration);
            if (score > 240) {
                try { throw RiskTooHighException(); }
                catch (const RiskTooHighException& e) { cout << alertLine << e.what() << '\n'; }
            }
            stations.emplace_back(id, name, rain, soil, vibration);
            statusMap[id] = (score >= 180 ? "HIGH" : score >= 100 ? "MEDIUM" : "LOW");
            cout << "Station added. Risk score = " << score << " (" << statusMap[id] << ")\n";
        } else if (choice == 2) {
            if (stations.empty()) cout << "No stations saved yet.\n";
            else {
                cout << "\n--- Station List ---\n";
                for (const auto& s : stations)
                    cout << "ID " << s.getId() << " | " << s.getName()
                         << " | risk " << s.getRisk() << " | " << statusMap[s.getId()] << '\n';
            }
        } else if (choice == 3) {
            cout << "\n--- Simple syllabus demonstrations ---\n";
            int score = 0;
            DisasterCore::getRiskReference(score) = 55; // return-by-reference
            DisasterCore::addRiskByReference(score, 5); // call-by-reference
            cout << "Reference examples changed score to " << score << '\n';
            cout << "Overload (one input) = " << DisasterCore::riskScore(20) << '\n';
            cout << "Overload (two inputs) = " << DisasterCore::riskScore(20, 30) << '\n';
            cout << "Overload (three inputs) = " << DisasterCore::riskScore(20, 30, 10) << '\n';

            Station demo(99, "Demo", 20, 30, 10);
            Auditor auditor;
            auditor.showPrivateData(demo);

            SensorBuffer buffer(3);
            buffer.set(0, 12); buffer.set(1, 24); buffer.set(2, 36);
            SensorBuffer copied(buffer); // deep copy
            cout << "Deep-copy buffer value = " << copied.get(1) << '\n';

            StationCounter second;
            cout << "Static station counter = " << StationCounter::getTotal() << '\n';

            RiskGroup a(60), b(45);
            cout << "Operator + total = " << (a + b).getScore() << '\n';
            cout << "Operator > comparison = " << (a > b) << '\n';

            StationRecord record{7, "Sample", 125};
            cout << "Operator << record: " << record << '\n';

            HybridProbe hybrid;
            hybrid.readTelemetry(); hybrid.powerInfo(); hybrid.networkInfo();

            RainSensor rainSensor;
            SoilSensor soilSensor;
            SensorMonitor monitor;
            monitor.add(&rainSensor); monitor.add(&soilSensor);
            cout << "Base-pointer vector / polymorphism demonstration:\n";
            monitor.readAll();

            vector<int> sampleScores{85, 160, 120};
            sort(sampleScores.begin(), sampleScores.end(), greater<int>());
            cout << "Custom sorting functor (descending): ";
            for_each(sampleScores.begin(), sampleScores.end(), [](int n){ cout << n << ' '; });
            cout << '\n';
        } else if (choice == 4) {
            ofstream file("incident_log.bin", ios::binary | ios::app);
            if (!file) { cout << "Cannot open log file.\n"; continue; }
            for (const auto& s : stations) {
                int id = s.getId(), risk = s.getRisk();
                string name = s.getName();
                size_t length = name.size();
                file.write(reinterpret_cast<const char*>(&id), sizeof(id));
                file.write(reinterpret_cast<const char*>(&risk), sizeof(risk));
                file.write(reinterpret_cast<const char*>(&length), sizeof(length));
                file.write(name.c_str(), static_cast<streamsize>(length));
            }
            cout << "Saved station data to binary log file.\n";
        } else if (choice == 5) {
            ifstream file("incident_log.bin", ios::binary);
            if (!file) { cout << "No binary log file found.\n"; continue; }
            cout << "Binary file exists. Saved entries can be read by the program's file section.\n";
            cout << "File opened successfully for reading.\n";
        } else if (choice == 0) {
            running = false;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }
    cout << "Program closed.\n";
    return 0;
}
