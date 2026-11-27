# ALF-EWG Beginner-Level C++ Project

Autonomous Landslide & Flash-Flood Early Warning Grid (demo)

## What it does
- Add sample monitoring stations and calculate a simple risk score.
- Show saved station records and low/medium/high status.
- Demonstrate required C++ OOP syllabus concepts through a menu option.
- Append station information to a binary file.

## Compile (C++17)
```bash
g++ -std=c++17 -Wall -Wextra alf_ewg.cpp -o alf_ewg
```
Run:
```bash
./alf_ewg
```
On Windows using MinGW:
```bash
g++ -std=c++17 -Wall -Wextra alf_ewg.cpp -o alf_ewg.exe
alf_ewg.exe
```

## Menu
1. Add station (ID, name, rainfall, soil moisture, vibration)
2. Show stations
3. Show simple OOP concept demonstrations
4. Append data to binary incident log
5. Open binary log for reading (existence check)
0. Exit

## Risk score (simple classroom model)
Risk score = rainfall + soil moisture + vibration.
- LOW: below 100
- MEDIUM: 100–179
- HIGH: 180 or more
A score above 240 triggers a custom exception demonstration.

**Educational demo only:** the score is not a real-world warning model and should not be used for safety decisions.
