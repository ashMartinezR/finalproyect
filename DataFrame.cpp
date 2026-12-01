    #include "DataFrame.h"
    #include <iostream>
    #include <iomanip>
    #include <fstream> 
    #include <sstream>
    #include <cmath>


    using namespace std;

    void initializeDataFrame(DataFrame& df) {
        df.count = 0;
    }

    void addObservation(DataFrame& df) {

        if (df.count >= MAX_OBSERVATIONS) {
            cout << "\nThe Data Frame is full.\n";
            return;
        }

        Observation newObservation = readObservation();

        // Check whether the ID already exists.
        for (int i = 0; i < df.count; i++) {
            if (df.observations[i].id == newObservation.id) {
                cout << "\nError: This ID already exists.\n";
                return;
            }
        }

        df.observations[df.count] = newObservation;
        df.count++;

        cout << "\nObservation added successfully!\n";
    }

    void deleteObservation(DataFrame& df) {

        if (df.count == 0) {
            cout << "\nThe Data Frame is empty.\n";
            return;
        }

        int searchID;

        cout << "\nEnter the ID of the observation to delete: ";
        cin >> searchID;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid ID.\n";
            return;
        }

        int position = -1;

        for (int i = 0; i < df.count; i++) {
            if (df.observations[i].id == searchID) {
                position = i;
                break;
            }
        }

        if (position == -1) {
            cout << "\nObservation not found.\n";
            return;
        }

        cout << "\nDeleting " << df.observations[position].state << ", "
            << df.observations[position].county << ", "
            << df.observations[position].totalVotes << "...\n";
        cout << "Done!\n";

        // Shift remaining observations to the left.
        for (int i = position; i < df.count - 1; i++) {
            df.observations[i] = df.observations[i + 1];
        }

        df.count--;
    }

    void displayDataFrame(const DataFrame& df) {

        if (df.count == 0) {
            cout << "\nThe Data Frame is empty.\n";
            return;
        }

        cout << "\n================ CORe DATA ANALYZER ================\n";

        cout << left
            << setw(8) << "ID"
            << setw(8) << "State"
            << setw(20) << "County"
            << setw(15) << "Total Votes"
            << setw(15) << "Dem. Votes"
            << setw(15) << "Rep. Votes"
            << "Dem. Share\n";

        cout << "---------------------------------------------------------------"
                "----------------\n";

        for (int i = 0; i < df.count; i++) {
            displayObservation(df.observations[i]);
        }

        cout << "\nTotal observations: " << df.count << "\n";
    }
    void displayObservationById(const DataFrame& df) {
        if (df.count == 0) {
            cout << "\nDid not find any observation with that id!\n";
            return;
        }

        int searchID;
        cout << "\nEnter the observation id: ";
        cin >> searchID;

        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nDid not find any observation with that id!\n";
            return;
        }

        cin.ignore(10000, '\n');

        for (int i = 0; i < df.count; i++) {
            if (df.observations[i].id == searchID) {
                cout << "\n";
                displayObservation(df.observations[i]);
                return;
            }
        }

        cout << "\nDid not find any observation with that id!\n";
    }

    void findObservationsByState(const DataFrame& df) {
        if (df.count == 0) {
            cout << "\nDid not find any Observation with that state!\n";
            return;
        }

        string targetState;
        cout << "\nEnter STATE name: ";
        cin >> targetState;

        bool found = false;

        for (int i = 0; i < df.count; i++) {
            if (df.observations[i].state == targetState) {
                if (!found) {
                    cout << "\n================ CORe DATA ANALYZER ================\n";
                    cout << left
                        << setw(8)  << "ID"
                        << setw(8)  << "State"
                        << setw(20) << "County"
                        << setw(15) << "Total Votes"
                        << setw(15) << "Dem. Votes"
                        << setw(15) << "Rep. Votes"
                        << "Dem. Share\n";
                    cout << "---------------------------------------------------------------"
                            "----------------\n";
                    found = true;
                }
                displayObservation(df.observations[i]);
            }
        }

        if (!found) {
            cout << "\nDid not find any Observation with that state!\n";
        }
    }
    void findObservationsByCounty(const DataFrame& df) {
        if (df.count == 0) {
            cout << "\nDid not find any observation associated with that county name!\n";
            return;
        }

        string targetCounty;
        cout << "\nEnter the county name: ";
        getline(cin, targetCounty);

        bool found = false;

        for (int i = 0; i < df.count; i++) {
            if (df.observations[i].county == targetCounty) {
                if (!found) {
                    cout << "\n================ CORe DATA ANALYZER ================\n";
                    cout << left
                        << setw(8)  << "ID"
                        << setw(8)  << "State"
                        << setw(20) << "County"
                        << setw(15) << "Total Votes"
                        << setw(15) << "Dem. Votes"
                        << setw(15) << "Rep. Votes"
                        << "Dem. Share\n";
                    cout << "---------------------------------------------------------------"
                            "----------------\n";
                    found = true;
                }
                displayObservation(df.observations[i]);
            }
        }

        if (!found) {
            cout << "\nDid not find any observation associated with that county name!\n";
        }
    }
    void saveObservationsToFile(const DataFrame& df) {
        ofstream outFile("swingStatesDF_50.csv");

        if (!outFile.is_open()) {
            cout << "\nCould not save to file!\n";
            return;
        }

        outFile << "id,state,county,total_votes,dem_votes,rep_votes,dem_share\n";

        for (int i = 0; i < df.count; i++) {
            outFile << df.observations[i].id << ","
                    << df.observations[i].state << ","
                    << df.observations[i].county << ","
                    << df.observations[i].totalVotes << ","
                    << df.observations[i].democraticVotes << ","
                    << df.observations[i].republicanVotes << ","
                    << fixed << setprecision(2) << df.observations[i].democraticShare << "\n";
        }

        outFile.close();
        cout << "\nYour observations were successfully saved!\n";
    }
    void loadObservationsFromFile(DataFrame& df) {
        ifstream inFile("swingStatesDF_50.csv");

        if (!inFile.is_open()) {
            cout << "\nCould not load file!\n";
            return;
        }

        df.count = 0;

        string line;
        getline(inFile, line); // Saltar cabecera

        bool overflow = false;

        while (getline(inFile, line)) {
            if (line.empty()) {
                continue;
            }

            if (df.count >= MAX_OBSERVATIONS) {
                overflow = true;
                break;
            }

            stringstream ss(line);
            string token;
            Observation obs;

            getline(ss, token, ',');
            obs.id = stoi(token);

            getline(ss, obs.state, ',');
            getline(ss, obs.county, ',');

            getline(ss, token, ',');
            obs.totalVotes = stoi(token);

            getline(ss, token, ',');
            obs.democraticVotes = stoi(token);

            getline(ss, token, ',');
            obs.republicanVotes = stoi(token);

            getline(ss, token, ',');
            obs.democraticShare = stod(token);

            df.observations[df.count] = obs;
            df.count++;
        }

        inFile.close();

        if (overflow) {
            cout << "\nWarning: File exceeded 100 observations. Remaining observations were not loaded.\n";
        }

        cout << "\nYour observations were successfully loaded!\n";
    }
    void createHistogram(const DataFrame& df) {
        cout << "\nHISTOGRAM OPTION\n";
        cout << "---------------------------------------------------\n";
        cout << "Column name: DEM SHARE\n";
        cout << "---------------------------------------------------\n\n";

        if (df.count == 0) {
            cout << "The data frame is empty!\n\n";
            return;
        }

        const int BINS = 10;
        int counts[BINS] = {0};

        for (int i = 0; i < df.count; i++) {
            double share = df.observations[i].democraticShare;
            int bin = static_cast<int>(share / 10.0);
            if (bin >= BINS) {
                bin = BINS - 1;
            }
            if (bin < 0) {
                bin = 0;
            }
            counts[bin]++;
        }

        int maxHeight = 0;
        for (int b = 0; b < BINS; b++) {
            if (counts[b] > maxHeight) {
                maxHeight = counts[b];
            }
        }

        char grid[MAX_OBSERVATIONS][BINS];
        for (int r = 0; r < maxHeight; r++) {
            for (int c = 0; c < BINS; c++) {
                grid[r][c] = (r < counts[c]) ? '*' : ' ';
            }
        }

        cout << "Observation count\n";
        for (int r = maxHeight - 1; r >= 0; r--) {
            cout << setw(2) << (r + 1) << " |";
            for (int c = 0; c < BINS; c++) {
                cout << "   " << grid[r][c] << "   ";
            }
            cout << "\n";
        }

        cout << " 0 + ----------------------------------------------------------------------\n";
        cout << "     0-10   10-20  20-30  30-40  40-50  50-60  60-70  70-80  80-90  90-100\n";
        cout << "     Democratic share (%)\n";
    }
    void calculateCentralTendency(const DataFrame& df) {
        string colName;
        cout << "\nEnter COLUMN name: ";
        getline(cin, colName);

        if (colName != "total_votes" && colName != "dem_votes" &&
            colName != "rep_votes" && colName != "dem_share") {
            cout << "\nThe selected column name is not valid!\n";
            return;
        }

        if (df.count == 0) {
            cout << "\nThe data frame is empty.\n";
            return;
        }

        double values[MAX_OBSERVATIONS];
        double sum = 0.0;

        for (int i = 0; i < df.count; i++) {
            double v = 0.0;
            if (colName == "total_votes") {
                v = df.observations[i].totalVotes;
            } else if (colName == "dem_votes") {
                v = df.observations[i].democraticVotes;
            } else if (colName == "rep_votes") {
                v = df.observations[i].republicanVotes;
            } else if (colName == "dem_share") {
                v = df.observations[i].democraticShare;
            }

            values[i] = v;
            sum += v;
        }

        for (int i = 0; i < df.count - 1; i++) {
            for (int j = 0; j < df.count - i - 1; j++) {
                if (values[j] > values[j + 1]) {
                    double temp = values[j];
                    values[j] = values[j + 1];
                    values[j + 1] = temp;
                }
            }
        }

        double mean = sum / df.count;
        double median = (df.count % 2 == 1)
                        ? values[df.count / 2]
                        : (values[(df.count / 2) - 1] + values[df.count / 2]) / 2.0;

        int maxFreq = 1;
        int currentFreq = 1;
        for (int i = 1; i < df.count; i++) {
            if (fabs(values[i] - values[i - 1]) < 1e-9) {
                currentFreq++;
                if (currentFreq > maxFreq) {
                    maxFreq = currentFreq;
                }
            } else {
                currentFreq = 1;
            }
        }

        cout << "\nCOLUMN : " << colName << "\n";
        cout << fixed << setprecision(2);
        cout << "MEAN : " << mean << "\n";
        cout << "MEDIAN : " << median << "\n";
        cout << "MODE : ";

        if (maxFreq == 1) {
            cout << "N/A\n";
        } else {
            currentFreq = 1;
            bool first = true;
            for (int i = 1; i <= df.count; i++) {
                if (i < df.count && fabs(values[i] - values[i - 1]) < 1e-9) {
                    currentFreq++;
                } else {
                    if (currentFreq == maxFreq) {
                        if (!first) {
                            cout << ", ";
                        }
                        if (colName == "dem_share") {
                            cout << fixed << setprecision(2) << values[i - 1];
                        } else {
                            cout << static_cast<long long>(llround(values[i - 1]));
                        }
                        first = false;
                    }
                    currentFreq = 1;
                }
            }
            cout << "\n";
        }
    }