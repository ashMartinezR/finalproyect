    #include <iostream>
    #include <limits>
    #include "DataFrame.h"

    using namespace std;

    void pressAnyKey() {
        cout << "\n<Press Enter to continue>";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int main() {

        DataFrame electionData;

        initializeDataFrame(electionData);

        int option;

        do {
            cout << "\n====================================\n";
            cout << "       CoRe DATA ANALYZER\n";
            cout << "====================================\n";

            cout << "1. Add Observation\n";
            cout << "2. Delete Observation\n";
            cout << "3. Display Data Frame\n";
            cout << "4. Display an observation\n";
            cout << "5. Find observation by state\n";
            cout << "6. Find observation by county\n";
            cout << "7. Save observation to file\n";
            cout << "8. Load observation from file\n";
            cout << "9. Create Histogram (Bonus)\n";
            cout << "10. Calculate Measures of Central Tendency\n";
            cout << "11. Exit application\n";

            cout << "====================================\n";
            cout << "Select an option: ";

            cin >> option;

            if (cin.fail() || cin.peek() != '\n') {
                cin.clear();
                cin.ignore(10000, '\n');

                cout << "\nInvalid option. Try again.\n";
                continue;
            }

            // Limpia el salto de línea pendiente para que getline funcione en 6 y 10
            cin.ignore(10000, '\n');

            switch (option) {

                case 1:
                    addObservation(electionData);
                    if (cin.peek() == '\n') cin.ignore();
                    pressAnyKey();
                    break;

                case 2:
                    deleteObservation(electionData);
                    if (cin.peek() == '\n') cin.ignore();
                    pressAnyKey();
                    break;

                case 3:
                    displayDataFrame(electionData);
                    pressAnyKey();
                    break;

                case 4:
                    displayObservationById(electionData);
                    pressAnyKey();
                    break;

                case 5:
                    findObservationsByState(electionData);
                    cin.ignore(10000, '\n');
                    pressAnyKey();
                    break;

                case 6:
                    findObservationsByCounty(electionData);
                    pressAnyKey();
                    break;

                case 7:
                    saveObservationsToFile(electionData);
                    pressAnyKey();
                    break;

                case 8:
                    loadObservationsFromFile(electionData);
                    pressAnyKey();
                    break;

                case 9:
                    createHistogram(electionData);
                    pressAnyKey();
                    break;

                case 10:
                    calculateCentralTendency(electionData);
                    pressAnyKey();
                    break;

                case 11:
                    cout << "\nExiting CoRe Data Analyzer...\n";
                    break;

                default:
                    cout << "\nInvalid option. Try again.\n";
            }

        } while (option != 11);

        return 0;
    }