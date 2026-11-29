#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>  // Builds the same clear advice for the screen and the saved report.
#include <cstdio>   // Removes the temporary text file after PDF creation.
#include <cstdlib>  // Stops safely if keyboard input is closed.
#include <cmath>    // Checks that input is a real, finite number.
#ifdef _WIN32
#include <direct.h> // Shows the exact saved PDF folder in Windows.
#endif
using namespace std;

// FUNCTION DECLARATIONS
// PDF helper: converts the finished report to a proper blue-and-black PDF.
bool createPdf(string textFilename, string pdfFilename);
void printReadable(string message); // Makes long feedback easy to read.
int askChoice(int lowest, int highest);
double askNumber(string prompt, double highest);
string chooseLocation();
string chooseSeason();
string chooseCrop(string season);
bool readCrop(string crop, double tempNeed[], double phNeed[], double waterNeed[]);
int getFirstYear(string season);
int getMonth(int day, int year);
string getSeason(int month);
int getSeasonDays(string season, int year);
bool readOneSeason(string location, string season, int yearToRead,
    double temp[], double rain[], double humidity[], int days[], int i);
double average(double numbers[], int size);
double smallest(double numbers[], int size);
double largest(double numbers[], int size);
string tempResult(double temp, double need[]);
string phResult(double ph, double need[]);
string temperatureAdvice(double temp, double need[]);
string soilAdvice(double ph, double need[]);
string waterAdvice(double irrigation);
// Extra checks for humidity and our project score.
int waterScore(double availableWater, double minimumWater);
void showHumidity(double humidity[]);
void showScore(int points[]);
int totalScore(int points[]);
string plantingDecision(int points[]);
string nextSteps(int points[], double temp[], double rain[],
    double humidity[], double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[]);
void showPlantingDecision(int points[], double temp[], double rain[],
    double humidity[], double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[]);
void showTemperature(double temp[], double need[]);
void showSoil(double soilPH, double need[]);
void showWater(double rain[], double irrigation, double need[]);
void saveReport(string farmer, string location, string season, string crop,
    int firstYear, double temp[], double rain[],
    double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[],
    double humidity[], int points[]);

int main() {
    cout << "\n====================================================\n";
    cout << "                      SMARTCROP\n";
    cout << "          Crop guidance for your farm\n";
    cout << "            INPUT CHECKS ACTIVE\n";
    cout << "====================================================\n\n";

    // Ask for the name and location ONCE.
    string farmer;
    cout << "Farmer's name: ";
    while (true) {
        if (!getline(cin, farmer)) {
            cout << "\nInput closed. SmartCrop is stopping.\n";
            return 0;
        }
        if (farmer.find_first_not_of(" \t") != string::npos)
            break;
        cout << "Please enter your name: ";
    }
    string location = chooseLocation();

    // DYNAMIC MEMORY ALLOCATION: make space for four historical seasons.
    // new[] reserves memory while the program runs.
    // These arrays can still be passed to our existing functions.
    double* temperatures = new double[4] {};
    double* rainfall = new double[4] {};
    double* pastHumidity = new double[4] {};
    int* days = new int[4] {};

    int again = 1;
    while (again == 1) {
        // Reset all four seasonal values before analyzing the NEXT crop.
        // Otherwise, totals from the previous analysis would be added again.
        for (int i = 0; i < 4; i++) {
            temperatures[i] = 0;
            rainfall[i] = 0;
            pastHumidity[i] = 0;
            days[i] = 0;
        }

        // Farmer can choose a NEW season and crop on each loop.
        string season = chooseSeason();
        string crop = chooseCrop(season);

        // Four numbers for temperature, four for pH, two for water.
        double tempNeed[4], phNeed[4], waterNeed[2];

        if (!readCrop(crop, tempNeed, phNeed, waterNeed)) {
            cout << "Could not read crop_requirements.csv.\n";
            break; // Exit loop so delete[] below still runs.
        }

        // Read numbers safely. Letters or symbols will not break the program.
        double soilPH = askNumber("Enter your soil pH (0 to 14): ", 14);
        double irrigation = askNumber("Enter planned irrigation for this season (mm): ", -1);

        int firstYear = getFirstYear(season);
        bool weatherReady = true;

        // Read and calculate the same four past seasons as before.
        for (int i = 0; i < 4; i++) {
            int yearToRead = firstYear + i;
            if (!readOneSeason(location, season, yearToRead,
                temperatures, rainfall, pastHumidity, days, i)) {
                cout << "Could not read " << location << ".csv.\n";
                weatherReady = false;
                break;
            }
            if (days[i] != getSeasonDays(season, yearToRead)) {
                cout << "Some weather days are missing in " << season
                    << " " << yearToRead << ".\n";
                weatherReady = false;
                break;
            }
            temperatures[i] = temperatures[i] / days[i];
            pastHumidity[i] = pastHumidity[i] / days[i];
        }

        if (weatherReady) {
            // THE SAME SCORING RULES AS BEFORE: water 4, temperature 3,
            // rainfall similarity 2, humidity similarity 1, soil pH 1.
            double meanTemp = average(temperatures, 4);
            double meanRain = average(rainfall, 4);
            int points[5] = { 0 };

            // Water: partial points from 0 to 4.
            points[0] = waterScore(meanRain + irrigation, waterNeed[0]);

            // Temperature: 3 points inside the crop's ideal range.
            if (meanTemp >= tempNeed[1] && meanTemp <= tempNeed[2]) {
                points[1] = 3;
            }

            // Rainfall: 2 points within +/-2 mm of the 4-season average.
            if (rainfall[3] >= meanRain - 2 && rainfall[3] <= meanRain + 2) {
                points[2] = 2;
            }

            // Humidity: 1 point within +/-3 percentage points.
            double meanHumidity = average(pastHumidity, 4);
            if (pastHumidity[3] >= meanHumidity - 3 &&
                pastHumidity[3] <= meanHumidity + 3) {
                points[3] = 1;
            }
            else {
                points[3] = 0;
            }

            // Soil pH: 1 point inside the crop's ideal range.
            if (soilPH >= phNeed[1] && soilPH <= phNeed[2]) {
                points[4] = 1;
            }

            cout << fixed << setprecision(2);
            cout << "\n\n====================================================\n";
            cout << "                  YOUR CROP RESULTS\n";
            cout << "====================================================\n\n";
            cout << "Farmer   : " << farmer << "\n";
            cout << "Location : " << location << ", Free State\n";
            cout << "Crop     : " << crop << "\n";
            cout << "Season   : " << season << "\n";

            cout << "\n----------------------------------------------------\n";
            cout << "               PAST WEATHER (4 SEASONS)\n";
            cout << "----------------------------------------------------\n";
            for (int i = 0; i < 4; i++) {
                cout << "\nSeason " << firstYear + i;
                if (season == "Summer") cout << "/" << firstYear + i + 1;
                cout << "\n";
                cout << "   Temperature : " << temperatures[i] << " C\n";
                cout << "   Rainfall    : " << rainfall[i] << " mm\n";
                cout << "   Humidity    : " << pastHumidity[i] << "%\n";
            }

            showTemperature(temperatures, tempNeed);
            showSoil(soilPH, phNeed);
            showWater(rainfall, irrigation, waterNeed);
            showHumidity(pastHumidity);
            showScore(points);
            showPlantingDecision(points, temperatures, rainfall,
                pastHumidity, soilPH, irrigation, tempNeed, phNeed, waterNeed);

            // A different file is saved for EACH analysis.
            saveReport(farmer, location, season, crop, firstYear, temperatures,
                rainfall, soilPH, irrigation, tempNeed, phNeed, waterNeed,
                pastHumidity, points);
        }

        cout << "\n====================================================\n";
        cout << "               ANALYZE ANOTHER CROP?\n";
        cout << "====================================================\n\n";
        cout << "1. Yes\n";
        cout << "2. No\n";
        cout << "Your choice: ";
        again = askChoice(1, 2);
    }

    // DYNAMIC MEMORY CLEANUP: release everything allocated using new[].
    // This runs whether the farmer chooses No or a file error ends the loop.
    delete[] temperatures;
    delete[] rainfall;
    delete[] pastHumidity;
    delete[] days;

    cout << "\n====================================================\n";
    cout << " Thank you for using SmartCrop!\n";
    cout << " Your PDF reports are available in the program folder.\n";
    cout << "====================================================\n";
    return 0;
}

// Only changes how words appear on the screen, not the calculations.
// Keeps each line short and respects blank lines between sections.
void printReadable(string message) {
    istringstream lines(message);
    string line;
    while (getline(lines, line)) {
        if (line.empty()) {
            cout << "\n";
            continue;
        }
        istringstream words(line);
        string word;
        int used = 0;
        while (words >> word) {
            int needed = (int)word.length();
            if (used > 0 && used + needed + 1 > 67) {
                cout << "\n";
                used = 0;
            }
            if (used > 0) {
                cout << " ";
                used++;
            }
            cout << word;
            used = used + needed;
        }
        cout << "\n";
    }
}

// Ask for one whole number from the menu. Read the ENTIRE line first.
// That way letters like "o" cannot leave cin in an error state.
int askChoice(int lowest, int highest) {
    string entry;
    int choice;
    string extra;

    while (true) {
        if (!getline(cin, entry)) {
            cout << "\nInput closed. SmartCrop is stopping.\n";
            exit(0);
        }

        istringstream input(entry);
        // The answer must be exactly one integer in the menu's range.
        if ((input >> choice) && !(input >> extra) &&
            choice >= lowest && choice <= highest) {
            return choice;
        }

        cout << "\nInvalid choice. Please enter a whole number from "
            << lowest << " to " << highest << ".\n";
        cout << "Your choice: ";
    }
}

// Read a number for soil pH or irrigation.
// highest = 14 for soil pH; -1 means irrigation has no upper limit.
double askNumber(string prompt, double highest) {
    string entry;
    double number;
    string extra;

    while (true) {
        cout << prompt;
        if (!getline(cin, entry)) {
            cout << "\nInput closed. SmartCrop is stopping.\n";
            exit(0);
        }

        istringstream input(entry);
        if ((input >> number) && !(input >> extra) &&
            isfinite(number) && number >= 0 &&
            (highest < 0 || number <= highest)) {
            return number;
        }

        if (highest < 0)
            cout << "Invalid input. Enter a number of 0 or more.\n\n";
        else
            cout << "Invalid input. Enter a number from 0 to "
            << highest << ".\n\n";
    }
}

string chooseLocation() {
    string locations[8] = { "Bethlehem", "Welkom", "Bloemfontein", "Kroonstad",
                           "Bothaville", "Ficksburg", "Harrismith", "Sasolburg" };
    cout << "\nChoose location:\n";
    for (int i = 0; i < 8; i++) cout << i + 1 << ". " << locations[i] << "\n";
    cout << "Your choice: ";
    return locations[askChoice(1, 8) - 1];
}

string chooseSeason() {
    string seasons[4] = { "Summer", "Autumn", "Winter", "Spring" };
    cout << "\nChoose season:\n";
    for (int i = 0; i < 4; i++) cout << i + 1 << ". " << seasons[i] << "\n";
    cout << "Your choice: ";
    return seasons[askChoice(1, 4) - 1];
}

string chooseCrop(string season) {
    string crops[5];
    int count = 0;
    if (season == "Summer") {
        crops[0] = "sunflowers"; crops[1] = "groundnuts";
        crops[2] = "sorghum"; crops[3] = "dry beans";
        crops[4] = "maize"; count = 5;
    }
    else if (season == "Spring") {
        crops[0] = "maize"; crops[1] = "soybeans";
        crops[2] = "sunflowers"; crops[3] = "sorghum";
        crops[4] = "dry beans"; count = 5;
    }
    else if (season == "Autumn") {
        crops[0] = "wheat"; crops[1] = "oats"; count = 2;
    }
    else {
        crops[0] = "wheat"; crops[1] = "oats";
        crops[2] = "barley"; count = 3;
    }
    cout << "\nChoose crop:\n";
    for (int i = 0; i < count; i++) cout << i + 1 << ". " << crops[i] << "\n";
    cout << "Your choice: ";
    return crops[askChoice(1, count) - 1];
}

// Crop CSV columns: crop, seasons, 4 temperature numbers,
// 4 pH numbers, 2 water numbers, and source websites.
bool readCrop(string crop, double tempNeed[], double phNeed[], double waterNeed[]) {
    ifstream file("crop_requirements.csv");
    if (!file.is_open()) return false;

    string line, name, seasons;
    getline(file, line); // Skip column headings.
    char comma;
    double values[10];

    while (getline(file, name, ',')) {
        getline(file, seasons, ',');

        if (name == crop) {
            for (int i = 0; i < 10; i++) {
                if (!(file >> values[i] >> comma)) return false;
            }
            for (int i = 0; i < 4; i++) tempNeed[i] = values[i];
            for (int i = 0; i < 4; i++) phNeed[i] = values[i + 4];
            waterNeed[0] = values[8];
            waterNeed[1] = values[9];
            return true;
        }
        getline(file, line); // Skip other crops.
    }
    return false;
}

// Which four historical years are available?
int getFirstYear(string season) {
    if (season == "Summer" || season == "Spring") return 2022;
    return 2023;
}

// Convert a day of the year (1 to 365/366) into a month (1 to 12).
int getMonth(int day, int year) {
    int monthDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (year % 4 == 0) monthDays[1] = 29; // Leap year in our data: 2024.
    int month = 1;
    while (month <= 12 && day > monthDays[month - 1]) {
        day = day - monthDays[month - 1];
        month++;
    }
    return month;
}

string getSeason(int month) {
    if (month == 12 || month <= 2) return "Summer";
    if (month <= 5) return "Autumn";
    if (month <= 8) return "Winter";
    return "Spring";
}

int getSeasonDays(string season, int year) {
    if (season == "Autumn" || season == "Winter") return 92;
    if (season == "Spring") return 91;
    // Summer includes December, followed by January and February.
    if ((year + 1) % 4 == 0) return 91;
    return 90;
}

// Read ONE past season from the seven-column NASA CSV file.
// We call this function four times, once for each historical year.
bool readOneSeason(string location, string season, int yearToRead,
    double temp[], double rain[], double humidity[], int days[], int i) {
    ifstream file(location + ".csv");
    if (!file.is_open()) return false;

    string text, dateText;
    getline(file, text); // Skip: YEAR,DOY,T_Average,T_Max,T_Min,Humidity,Rainfall.
    if (text.find("Humidity") == string::npos ||
        text.find("Rainfall") == string::npos) return false;

    int year, previousYear = 0, day = 0;
    double temperature, hottest, coldest, relativeHumidity, rainfall;
    char comma;

    while (file >> year >> comma) {
        getline(file, dateText, ','); // Skip the DOY column.
        if (!(file >> temperature >> comma >> hottest >> comma
            >> coldest >> comma >> relativeHumidity >> comma >> rainfall)) return false;
        file.ignore(1000, '\n'); // Go to the next row.

        if (year != previousYear) {
            day = 0; // Start counting days again in January.
            previousYear = year;
        }
        day++;

        int month = getMonth(day, year);
        int startYear = year;
        if (month == 1 || month == 2) startYear = year - 1;

        if (getSeason(month) == season && startYear == yearToRead) {
            if (temperature > -900 && hottest > -900 &&
                coldest > -900 && rainfall >= 0 &&
                relativeHumidity >= 0 && relativeHumidity <= 100) {
                temp[i] = temp[i] + temperature;
                rain[i] = rain[i] + rainfall;
                // Add today's humidity to this season's humidity total.
                humidity[i] = humidity[i] + relativeHumidity;
                days[i]++;
            }
        }
    }
    file.close();
    return true;
}

double average(double numbers[], int size) {
    double total = 0;
    for (int i = 0; i < size; i++) total = total + numbers[i];
    return total / size;
}

double smallest(double numbers[], int size) {
    double answer = numbers[0];
    for (int i = 1; i < size; i++) {
        if (numbers[i] < answer) answer = numbers[i];
    }
    return answer;
}

double largest(double numbers[], int size) {
    double answer = numbers[0];
    for (int i = 1; i < size; i++) {
        if (numbers[i] > answer) answer = numbers[i];
    }
    return answer;
}

string tempResult(double temp, double need[]) {
    if (temp < need[0]) return "Below the recorded temperature range";
    if (temp < need[1]) return "Colder than ideal";
    if (temp <= need[2]) return "Within the ideal temperature range";
    if (temp <= need[3]) return "Hotter than ideal";
    return "Above the recorded temperature range";
}

string phResult(double ph, double need[]) {
    if (ph < need[0]) return "Below the recorded soil pH range";
    if (ph < need[1]) return "More acidic than ideal";
    if (ph <= need[2]) return "Within the ideal soil pH range";
    if (ph <= need[3]) return "More alkaline than ideal";
    return "Above the recorded soil pH range";
}

// These short advice functions contain research-based explanations.
// They return words, not scores. This keeps the report easy to understand.
string temperatureAdvice(double value, double need[]) {
    if (value < need[0]) {
        return "The past seasons were much colder than this crop prefers. "
            "Do not rush planting. Ask a local agricultural adviser whether a "
            "warmer planting period or a different crop would be safer.";
    }
    else if (value < need[1]) {
        return "The past seasons were cooler than ideal. Consider planting later, "
            "when conditions are warmer, if that suits this crop's growing season. "
            "Check the local forecast before choosing a planting date.";
    }
    else if (value <= need[2]) {
        return "Past temperatures were in the crop's preferred range. This is a "
            "good sign. Check the forecast for heat waves or cold nights before "
            "planting and during early growth.";
    }
    else if (value <= need[3]) {
        return "Past temperatures were warmer than ideal. Consider an earlier "
            "or cooler planting period, if suitable for this crop, and plan to "
            "monitor soil moisture more often. Ask about heat-tolerant varieties.";
    }
    return "Past temperatures were above the crop's recorded range. "
        "Delay planting until a cooler suitable period, or consider a crop or "
        "variety better suited to the heat. Ask a local agricultural adviser.";
}

string soilAdvice(double value, double need[]) {
    if (value < need[0]) {
        return "Your soil is much more acidic than this crop can usually tolerate. "
            "Test the soil before planting. Ask an agricultural adviser whether "
            "lime or a different crop is appropriate. Do not add lime without a test.";
    }
    else if (value < need[1]) {
        return "Your soil is more acidic than ideal. Arrange a soil test and ask "
            "whether treatment is needed before planting. Do not guess how much "
            "lime to use; the correct amount depends on the soil.";
    }
    else if (value <= need[2]) {
        return "Your soil pH is in the preferred range. Keep it that way, but "
            "remember that a suitable pH does not mean the soil has enough "
            "nutrients. A soil test can help you plan fertilizer.";
    }
    else if (value <= need[3]) {
        return "Your soil is more alkaline than ideal. Get a soil test and ask "
            "about suitable nutrients or soil treatment before planting. "
            "Do not try to change the pH without advice.";
    }
    return "Your soil is more alkaline than this crop usually tolerates. "
        "Test the soil and consult an agricultural adviser before planting. "
        "A different crop may be a better choice if the pH cannot be corrected.";
}

string waterAdvice(double irrigation) {
    if (irrigation == 0) {
        return "You have not planned irrigation. Check whether rain and stored "
            "soil moisture will be reliable through the crop's growing period. "
            "If not, secure a backup water source before planting.";
    }
    return "You plan to irrigate. Make sure the water source can supply the "
        "crop during dry periods. Apply water according to soil moisture and "
        "the crop's growth stage; adding too much can cause waterlogging.";
}

void showTemperature(double temp[], double need[]) {
    double value = average(temp, 4);
    cout << "\n----------------------------------------------------\n";
    cout << "  TEMPERATURE\n";
    cout << "----------------------------------------------------\n\n";
    cout << "  Past average       : " << value << " C\n";
    cout << "  Crop's ideal range : " << need[1] << " to " << need[2] << " C\n";
    cout << "  Coolest season     : " << smallest(temp, 4) << " C\n";
    cout << "  Warmest season     : " << largest(temp, 4) << " C\n\n";
    cout << "  RESULT: " << tempResult(value, need) << "\n";
    if (value < need[1]) cout << "  Below ideal by " << need[1] - value << " C\n";
    if (value > need[2]) cout << "  Above ideal by " << value - need[2] << " C\n";
    cout << "\n  WHAT THIS MEANS:\n\n";
    printReadable(temperatureAdvice(value, need));
    cout << "\n";
}

void showSoil(double soilPH, double need[]) {
    cout << "\n----------------------------------------------------\n";
    cout << "  SOIL pH\n";
    cout << "----------------------------------------------------\n\n";
    cout << "  Your soil pH       : " << soilPH << "\n";
    cout << "  Crop's ideal range : " << need[1] << " to " << need[2] << "\n\n";
    cout << "  RESULT: " << phResult(soilPH, need) << "\n";
    if (soilPH < need[1]) cout << "  Below ideal by " << need[1] - soilPH << "\n";
    if (soilPH > need[2]) cout << "  Above ideal by " << soilPH - need[2] << "\n";
    cout << "\n  WHAT THIS MEANS:\n\n";
    printReadable(soilAdvice(soilPH, need));
    cout << "\n";
}

void showWater(double rain[], double irrigation, double need[]) {
    double meanRain = average(rain, 4);
    double lowRain = smallest(rain, 4);
    double highRain = largest(rain, 4);
    double estimatedWater = meanRain + irrigation;
    cout << "\n----------------------------------------------------\n";
    cout << "  WATER AND IRRIGATION\n";
    cout << "----------------------------------------------------\n\n";
    cout << "  Past average rainfall : " << meanRain << " mm\n";
    cout << "  Driest past season    : " << lowRain << " mm\n";
    cout << "  Wettest past season   : " << highRain << " mm\n";
    cout << "  Your planned irrigation: " << irrigation << " mm\n";
    cout << "  Rainfall + irrigation : " << estimatedWater << " mm\n";
    cout << "  Crop's water guide    : " << need[0] << " to " << need[1] << " mm\n";
    cout << "\n  WATER POINTS: " << waterScore(estimatedWater, need[0]) << " / 4\n\n";
    if (estimatedWater < need[0]) {
        cout << "  NEEDS ATTENTION: The estimated water is "
            << need[0] - estimatedWater << " mm below the guide.\n\n";
        cout << "  WHAT TO DO:\n\n";
        printReadable("Plan for a more reliable water supply. You may need to increase irrigation. If you cannot supply enough water throughout the growing period, do not plant yet.");
        cout << "\n";
        printReadable("This difference is only a rough estimate, NOT an exact amount of water to add. Check soil moisture and rainfall before changing irrigation.");
    }
    else if (estimatedWater > need[1]) {
        cout << "  NEEDS ATTENTION: The estimate is above the guide.\n\n";
        cout << "  WHAT TO DO:\n\n";
        printReadable("Do not add water automatically. Check soil moisture and drainage. Reduce unnecessary watering if the soil is already wet.");
    }
    else {
        cout << "  GOOD: The estimate reaches the water guide.\n\n";
        cout << "  WHAT TO DO:\n\n";
        printReadable("Keep a dependable water plan. Check actual rainfall and soil moisture throughout the season.");
    }
    cout << "\n  IMPORTANT:\n\n";
    printReadable("The rainfall figures cover three months. The crop's water guide may cover a longer growing period.");
    cout << "\n";
    printReadable(waterAdvice(irrigation));
    cout << "\n";
}

// Save a PDF report in the same Working Directory.
void saveReport(string farmer, string location, string season, string crop,
    int firstYear, double temp[], double rain[],
    double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[],
    double humidity[], int points[]) {
    // Use a new numbered filename every time so older reports are kept.
    int reportNumber = 1;
    string filename, pdfFilename;
    while (true) {
        string name = "SmartCrop_" + location + "_" + season + "_"
            + crop + "_" + to_string(reportNumber);
        filename = name + ".txt"; // Temporary text while building PDF.
        pdfFilename = name + ".pdf"; // Final report for the farmer.
        ifstream existingFile(pdfFilename, ios::binary);
        if (!existingFile.is_open()) break;
        existingFile.close();
        reportNumber++;
    }

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Sorry, your report could not be saved. Please check the folder.\n";
        return;
    }

    file << fixed << setprecision(2);
    file << "SMARTCROP - YOUR CROP REPORT\n";
    file << "Farmer: " << farmer << "\n";
    file << "Location: " << location << ", Free State, South Africa\n";
    file << "Season: " << season << " | Crop: " << crop << "\n\n";

    int total = totalScore(points);
    file << "YOUR SCORE-BASED PLANTING RESULT\n";
    file << plantingDecision(points) << "\n";
    file << "Your crop received " << total << " out of 11 points.\n";
    file << "SmartCrop suggests PLANT at 8 points or more, "
        << "and DO NOT PLANT below 8 points.\n";
    if (total >= 8)
        file << "Your score meets this guideline. Read the action steps below "
        << "before deciding whether it is safe to plant.\n";
    else
        file << "Your results are below this score. Review the conditions "
        << "that received fewer points before planting.\n";

    file << "\nHOW YOUR CROP SCORED\n";
    file << "Water available: " << points[0] << "/4 points\n";
    file << "Temperature: " << points[1] << "/3 points\n";
    file << "Rainfall pattern: " << points[2] << "/2 points\n";
    file << "Humidity pattern: " << points[3] << "/1 point\n";
    file << "Soil pH: " << points[4] << "/1 point\n";
    file << "Total: " << total << "/11\n";

    // Give practical advice immediately after the result and points.
    file << "\nYOUR NEXT STEPS\n";
    file << nextSteps(points, temp, rain, humidity, soilPH, irrigation,
        tempNeed, phNeed, waterNeed);

    file << "\nWEATHER DURING THE PAST FOUR SEASONS\n";
    for (int i = 0; i < 4; i++) {
        file << firstYear + i;
        if (season == "Summer") file << "/" << firstYear + i + 1;
        file << ": temperature " << temp[i] << " C, rainfall " << rain[i]
            << " mm, humidity " << humidity[i] << "%\n";
    }

    double meanTemp = average(temp, 4);
    file << "\nTEMPERATURE\n";
    file << "Average past temperature: " << meanTemp << " C. "
        << "Preferred range: " << tempNeed[1] << " to " << tempNeed[2] << " C.\n";
    file << "Coldest season's average: " << smallest(temp, 4)
        << " C. Warmest: " << largest(temp, 4) << " C.\n";
    file << "Your result: " << tempResult(meanTemp, tempNeed) << ".\n";
    if (meanTemp < tempNeed[1]) file << "This is " << tempNeed[1] - meanTemp << " C below the preferred range.\n";
    if (meanTemp > tempNeed[2]) file << "This is " << meanTemp - tempNeed[2] << " C above the preferred range.\n";
    file << temperatureAdvice(meanTemp, tempNeed) << "\n";

    file << "\nYOUR SOIL\n";
    file << "Your soil pH: " << soilPH << ". Preferred range: "
        << phNeed[1] << " to " << phNeed[2] << ".\n";
    file << "Your result: " << phResult(soilPH, phNeed) << ".\n";
    if (soilPH < phNeed[1]) file << "Your pH is " << phNeed[1] - soilPH << " below the preferred range.\n";
    if (soilPH > phNeed[2]) file << "Your pH is " << soilPH - phNeed[2] << " above the preferred range.\n";
    file << soilAdvice(soilPH, phNeed) << "\n";

    double meanRain = average(rain, 4);
    double lowRain = smallest(rain, 4);
    double highRain = largest(rain, 4);
    double estimatedWater = meanRain + irrigation;
    file << "\nWATER\n";
    file << "Average rainfall in the chosen season over four years: " << meanRain << " mm.\n";
    file << "Driest season: " << lowRain << " mm. Wettest season: " << highRain << " mm.\n";
    file << "Your planned irrigation: " << irrigation << " mm.\n";
    file << "Past rainfall average + your irrigation: " << estimatedWater
        << " mm (before losses).\n";
    file << "Crop's water guide for its growing period: "
        << waterNeed[0] << " to " << waterNeed[1] << " mm.\n";
    file << "Water points: " << points[0] << "/4.\n";
    if (estimatedWater < waterNeed[0]) {
        file << "This estimate is " << waterNeed[0] - estimatedWater
            << " mm below the minimum in the crop's water guide. "
            << "ACTION: Consider increasing planned irrigation or arranging a "
            << "reliable water source. If you cannot provide enough water "
            << "throughout growth, DO NOT PLANT this crop yet. The difference "
            << "is only a rough comparison, NOT an exact irrigation instruction. "
            << "Check soil moisture, forecasts and the crop's growing period.\n";
    }
    else if (estimatedWater > waterNeed[1])
        file << "ACTION: Do not add water automatically. Check soil moisture "
        << "and drainage, and avoid unnecessary irrigation when the soil is wet.\n";
    else
        file << "ACTION: Keep a dependable water plan and check actual "
        << "rainfall and soil moisture throughout growth.\n";
    file << "The rainfall estimate covers three months; the crop's growing "
        << "period may be longer.\n";
    file << waterAdvice(irrigation) << "\n";

    double meanHumidity = average(humidity, 4);
    file << "\nHUMIDITY (MOISTURE IN THE AIR)\n";
    file << "Past four seasonal averages: ";
    for (int i = 0; i < 4; i++) file << humidity[i] << "% ";
    file << "\nAverage across those seasons: " << meanHumidity << "%\n";
    file << "Most recent season: " << humidity[3] << "%\n";
    file << "We compare the last season with " << meanHumidity - 3 << "% to "
        << meanHumidity + 3 << "% (3 percentage points on either side).\n";
    if (points[3] == 1)
        file << "The last season was close to the four-season average: 1/1 point.\n";
    else
        file << "The last season was not close to the four-season average: 0/1 point.\n";
    file << "This uses past humidity, not a prediction for the next season.\n";


    file.close();
    if (createPdf(filename, pdfFilename)) {
        remove(filename.c_str()); // Keep only the PDF report.
        cout << "\n----------------------------------------------------\n";
        cout << "  PDF REPORT SAVED SUCCESSFULLY\n\n";
        cout << "  File: " << pdfFilename << "\n";
#ifdef _WIN32
        char folder[1024];
        if (_getcwd(folder, 1024) != nullptr)
            cout << "  Folder: " << folder << "\n";
#endif
        cout << "----------------------------------------------------\n";
    }
    else {
        cout << "\nCould not create the PDF. Your text backup was saved as: "
            << filename << "\n";
    }
}




// Create an ordinary PDF using only standard C++ (no extra libraries).
// The PDF uses a WHITE page, BLUE headings and BLACK body text.
// Longer reports are automatically continued on the next page.
// The existing calculation and farmer advice functions are not changed.
string pdfSafe(string value) {
    string answer;
    for (int i = 0; i < (int)value.size(); i++) {
        char c = value[i];
        if (c == '(' || c == ')' || c == '\\') answer += '\\';
        if (c == '\r' || c == '\n') continue;
        answer += c;
    }
    return answer;
}

bool pdfHeading(string line) {
    const string headings[] = {
        "YOUR SCORE-BASED PLANTING RESULT", "HOW YOUR CROP SCORED",
        "YOUR NEXT STEPS", "WEATHER DURING THE PAST FOUR SEASONS",
        "TEMPERATURE", "YOUR SOIL", "WATER",
        "HUMIDITY (MOISTURE IN THE AIR)",
        "1. WATER", "2. TEMPERATURE", "3. SOIL pH",
        "4. RAINFALL PATTERN", "5. HUMIDITY", "FINAL ADVICE"
    };
    for (int i = 0; i < 14; i++) {
        if (line == headings[i]) return true;
    }
    return false;
}

bool createPdf(string textFilename, string pdfFilename) {
    ifstream input(textFilename);
    if (!input.is_open()) return false;

    const int maxPages = 40;
    string pages[maxPages]; // PDF drawing instructions for each page.
    int page = 0;
    int y = 748; // Text moves down the page as lines are added.

    // Add the header at the top of a new white A4 page.
    pages[0] += "0.08 0.30 0.64 rg 50 798 495 2 re f\n";
    pages[0] += "BT /F2 12 Tf 0.08 0.30 0.64 rg "
        "50 808 Td (SMARTCROP  |  FARMER REPORT) Tj ET\n";
    pages[0] += "0.75 0.81 0.89 RG 50 785 m 545 785 l S\n";

    string line;
    while (getline(input, line)) {
        if (line.empty()) { y -= 10; continue; }

        bool title = (line == "SMARTCROP - YOUR CROP REPORT");
        bool heading = pdfHeading(line);
        bool result = (line == "PLANT" || line == "DO NOT PLANT");
        bool action = (line.find("WHAT TO DO:") == 0);

        // Keep a heading with the text immediately below it.
        if (heading && y < 135) y = 0;

        // Wrap paragraphs to fit inside the paper margins.
        istringstream words(line);
        string word, current;
        const int limit = (title || heading || result) ? 65 : 91;
        while (words >> word) {
            if (!current.empty() && current.size() + word.size() + 1 > (size_t)limit) {
                if (y < 77) {
                    page++;
                    if (page >= maxPages) return false;
                    y = 748;
                    pages[page] += "0.08 0.30 0.64 rg 50 798 495 2 re f\n";
                    pages[page] += "BT /F2 12 Tf 0.08 0.30 0.64 rg "
                        "50 808 Td (SMARTCROP  |  FARMER REPORT) Tj ET\n";
                    pages[page] += "0.75 0.81 0.89 RG 50 785 m 545 785 l S\n";
                }
                string font = (title || heading || result || action) ? "F2" : "F1";
                string size = title ? "16" : (heading || result ? "11" : "10");
                string rgb = (title || heading || result || action) ? "0.08 0.30 0.64" : "0 0 0";
                pages[page] += "BT /" + font + " " + size + " Tf " + rgb
                    + " rg 50 " + to_string(y) + " Td (" + pdfSafe(current) + ") Tj ET\n";
                y -= (title ? 23 : (heading ? 19 : 15));
                current.clear();
            }
            if (!current.empty()) current += " ";
            current += word;
        }
        if (!current.empty()) {
            if (y < 77) {
                page++;
                if (page >= maxPages) return false;
                y = 748;
                pages[page] += "0.08 0.30 0.64 rg 50 798 495 2 re f\n";
                pages[page] += "BT /F2 12 Tf 0.08 0.30 0.64 rg "
                    "50 808 Td (SMARTCROP  |  FARMER REPORT) Tj ET\n";
                pages[page] += "0.75 0.81 0.89 RG 50 785 m 545 785 l S\n";
            }
            string font = (title || heading || result || action) ? "F2" : "F1";
            string size = title ? "16" : (heading || result ? "11" : "10");
            string rgb = (title || heading || result || action) ? "0.08 0.30 0.64" : "0 0 0";
            pages[page] += "BT /" + font + " " + size + " Tf " + rgb
                + " rg 50 " + to_string(y) + " Td (" + pdfSafe(current) + ") Tj ET\n";
            y -= (title ? 23 : (heading ? 19 : 15));
        }
        if (heading) {
            pages[page] += "0.65 0.76 0.90 RG 50 " + to_string(y + 7)
                + " m 545 " + to_string(y + 7) + " l S\n";
            y -= 6;
        }
    }
    input.close();

    int pageCount = page + 1;
    for (int i = 0; i < pageCount; i++) {
        pages[i] += "0.75 0.81 0.89 RG 50 53 m 545 53 l S\n";
        pages[i] += "BT /F1 9 Tf 0 0 0 rg 50 38 Td "
            "(SmartCrop  |  Farming decisions informed by past weather) Tj ET\n";
        pages[i] += "BT /F1 9 Tf 0 0 0 rg 501 38 Td (" +
            to_string(i + 1) + " / " + to_string(pageCount) + ") Tj ET\n";
    }

    ofstream pdf(pdfFilename, ios::binary);
    if (!pdf.is_open()) return false;
    int numObjects = 4 + 2 * pageCount;
    long offsets[85] = { 0 }; // Enough for the maximum 40 pages.
    pdf << "%PDF-1.4\n";

    offsets[1] = (long)pdf.tellp();
    pdf << "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";

    offsets[2] = (long)pdf.tellp();
    pdf << "2 0 obj\n<< /Type /Pages /Count " << pageCount << " /Kids [";
    for (int i = 0; i < pageCount; i++) pdf << 5 + 2 * i << " 0 R ";
    pdf << "] >>\nendobj\n";

    offsets[3] = (long)pdf.tellp();
    pdf << "3 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica "
        ">>\nendobj\n";

    offsets[4] = (long)pdf.tellp();
    pdf << "4 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold "
        ">>\nendobj\n";

    for (int i = 0; i < pageCount; i++) {
        int pageId = 5 + 2 * i;
        int contentId = pageId + 1;
        offsets[pageId] = (long)pdf.tellp();
        pdf << pageId << " 0 obj\n<< /Type /Page /Parent 2 0 R "
            "/MediaBox [0 0 595 842] /Resources << /Font << "
            "/F1 3 0 R /F2 4 0 R >> >> /Contents "
            << contentId << " 0 R >>\nendobj\n";
        offsets[contentId] = (long)pdf.tellp();
        pdf << contentId << " 0 obj\n<< /Length " << pages[i].size()
            << " >>\nstream\n";
        pdf << pages[i];
        pdf << "endstream\nendobj\n";
    }

    long xrefPosition = (long)pdf.tellp();
    pdf << "xref\n0 " << numObjects + 1 << "\n";
    pdf << "0000000000 65535 f \n";
    for (int i = 1; i <= numObjects; i++) {
        pdf << setw(10) << setfill('0') << offsets[i]
            << " 00000 n \n";
    }
    pdf << "trailer\n<< /Size " << numObjects + 1
        << " /Root 1 0 R >>\nstartxref\n" << xrefPosition
        << "\n%%EOF\n";
    pdf.close();
    return pdf.good();
}

// Partial water points, chosen by OUR GROUP for the school project.
// We compare historical 3-month rainfall + planned irrigation with the crop's
// MINIMUM growing-period water reference. These periods may be different;
// this is a simplified screening score, not confirmed usable crop water.
int waterScore(double availableWater, double minimumWater) {
    if (minimumWater <= 0 || availableWater < 0) return 0;
    if (availableWater >= minimumWater) return 4;
    if (availableWater >= 0.75 * minimumWater) return 3;
    if (availableWater >= 0.50 * minimumWater) return 2;
    if (availableWater >= 0.25 * minimumWater) return 1;
    return 0;
}

void showHumidity(double humidity[]) {
    double meanHumidity = average(humidity, 4);
    double latestHumidity = humidity[3];
    cout << "\n----------------------------------------------------\n";
    cout << "  HUMIDITY (MOISTURE IN THE AIR)\n";
    cout << "----------------------------------------------------\n\n";
    for (int i = 0; i < 4; i++) {
        cout << "  Past season " << i + 1 << " : " << humidity[i] << "%\n";
    }
    cout << "\n  Four-season average : " << meanHumidity << "%\n";
    cout << "  Most recent season  : " << latestHumidity << "%\n";
    cout << "  Accepted range      : " << meanHumidity - 3
        << "% to " << meanHumidity + 3 << "%\n\n";
    if (latestHumidity >= meanHumidity - 3 &&
        latestHumidity <= meanHumidity + 3) {
        cout << "  RESULT: Close to the past average (1/1 point)\n";
    }
    else {
        cout << "  RESULT: Outside the comparison range (0/1 point)\n";
    }
    cout << "\n  NOTE:\n\n";
    printReadable("This only checks past humidity. It cannot predict next season's humidity.");
    cout << "\n";
}

void showScore(int points[]) {
    cout << "\n====================================================\n";
    cout << "                 YOUR CROP'S SCORE\n";
    cout << "====================================================\n\n";
    cout << "  Available water  : " << points[0] << " / 4\n";
    cout << "  Temperature      : " << points[1] << " / 3\n";
    cout << "  Rainfall pattern : " << points[2] << " / 2\n";
    cout << "  Humidity pattern : " << points[3] << " / 1\n";
    cout << "  Soil pH          : " << points[4] << " / 1\n";
    cout << "\n  --------------------------------------\n";
    cout << "  TOTAL SCORE      : " << totalScore(points) << " / 11\n";
    cout << "  --------------------------------------\n\n";
    cout << "  PLANT needs at least 8 out of 11 points.\n\n";
}

// The same calculation as before: add five factor scores.
int totalScore(int points[]) {
    return points[0] + points[1] + points[2] + points[3] + points[4];
}

// Same rule as before: 8 or more means PLANT.
string plantingDecision(int points[]) {
    if (totalScore(points) >= 8) return "PLANT";
    return "DO NOT PLANT";
}

// Farmer advice based on the actual values, not just the score.
// The advice is used in BOTH the console and the saved report.
// This function does NOT change the 8/11 scoring rule.
string nextSteps(int points[], double temp[], double rain[],
    double humidity[], double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[]) {

    ostringstream advice; // Collects the sentences just like cout collects output.
    advice << fixed << setprecision(2);
    double meanRain = average(rain, 4);
    double availableWater = meanRain + irrigation;
    double meanTemp = average(temp, 4);
    double meanHumidity = average(humidity, 4);

    // 1. WATER: show the estimated gap AND a possible new irrigation plan.
    advice << "\n1. WATER\n\n";
    if (availableWater < waterNeed[0]) {
        double gap = waterNeed[0] - availableWater;
        double possibleIrrigation = irrigation + gap;
        advice << "Your rainfall + planned irrigation is " << availableWater
            << " mm, while the crop's minimum water guide is "
            << waterNeed[0] << " mm.\n";
        advice << "\nYour estimated gap is " << gap << " mm.\n";
        advice << "\nFor this SIMPLE comparison, you would need about " << gap
            << " mm of additional water. That would change your planned "
            << "irrigation from " << irrigation << " mm to about "
            << possibleIrrigation << " mm if rainfall stayed the same.\n";
        advice << "\nWHAT TO DO: Check whether you can safely provide enough water "
            << "throughout the crop's growth. If you cannot, DO NOT PLANT "
            << "this crop yet; consider a lower-water crop or another season.\n";
        advice << "\nIMPORTANT: This is NOT an exact irrigation prescription. "
            << "Rainfall covers 3 months, but the water guide may cover a "
            << "longer growing period. Actual water needs also depend on "
            << "rainfall, soil and irrigation losses.\n";
    }
    else if (availableWater > waterNeed[1]) {
        advice << "Your water estimate is " << availableWater
            << " mm, above the crop's upper water guide of "
            << waterNeed[1] << " mm.\n";
        advice << "\nWHAT TO DO: Do not increase irrigation automatically. Check "
            << "soil moisture and drainage; reduce unnecessary watering "
            << "if the soil is already wet.\n";
    }
    else {
        advice << "Your water estimate is " << availableWater
            << " mm, within the crop's water guide of " << waterNeed[0]
            << " to " << waterNeed[1] << " mm.\n";
        advice << "\nWHAT TO DO: Keep a reliable water source and monitor soil "
            << "moisture. A seasonal total does not guarantee enough water "
            << "at every growing stage.\n";
    }

    // 2. TEMPERATURE: state how far outside the crop's ideal range it is.
    advice << "\n2. TEMPERATURE\n\n";
    if (meanTemp < tempNeed[1]) {
        advice << "Past average temperature is " << meanTemp << " C, which is "
            << tempNeed[1] - meanTemp << " C below the preferred minimum ("
            << tempNeed[1] << " C).\n";
        advice << "\nWHAT TO DO: Check whether a later, warmer planting time or "
            << "a cold-tolerant variety is suitable. Ask a local adviser "
            << "before planting in cool conditions.\n";
    }
    else if (meanTemp > tempNeed[2]) {
        advice << "Past average temperature is " << meanTemp << " C, which is "
            << meanTemp - tempNeed[2] << " C above the preferred maximum ("
            << tempNeed[2] << " C).\n";
        advice << "\nWHAT TO DO: Ask about a cooler planting period or a "
            << "heat-tolerant variety. Plan for possible heat and water stress.\n";
    }
    else {
        advice << "Past average temperature is within the crop's preferred "
            << "range.\nWHAT TO DO: Check the current forecast for extreme "
            << "heat or cold before planting.\n";
    }

    // 3. SOIL pH: explain HOW to move toward the preferred range.
    advice << "\n3. SOIL pH\n\n";
    if (soilPH < phNeed[1]) {
        advice << "Your soil pH is " << soilPH << ". It is "
            << phNeed[1] - soilPH << " below the crop's preferred minimum of "
            << phNeed[1] << ". Your soil is more acidic than ideal.\n";
        advice << "\nWHAT TO DO: A soil test can tell you whether agricultural lime "
            << "could RAISE the pH. Ask for a recommended lime amount based "
            << "on soil type and test results; do not guess the dose. "
            << "Test again before planting.\n";
    }
    else if (soilPH > phNeed[2]) {
        advice << "Your soil pH is " << soilPH << ". It is "
            << soilPH - phNeed[2] << " above the crop's preferred maximum of "
            << phNeed[2] << ". Your soil is more alkaline than ideal.\n";
        advice << "\nWHAT TO DO: Test the soil. An adviser may recommend elemental "
            << "sulfur to LOWER pH in some soils, or nutrient management. "
            << "Some lime-rich soils are difficult to acidify; another "
            << "crop may be more practical. Do not guess the sulfur dose.\n";
    }
    else {
        advice << "Your soil pH is within the crop's preferred range. "
            << "ACTION: Do not add lime or sulfur just to change pH. "
            << "Keep checking soil nutrients with soil tests.\n";
    }

    // 4. RAINFALL: the similarity check is NOT a crop rainfall requirement.
    advice << "\n4. RAINFALL PATTERN\n\n";
    if (points[2] == 0) {
        advice << "The last season had " << rain[3] << " mm of rain; the "
            << "four-season average was " << meanRain << " mm.\n";
        advice << "\nWHAT TO DO: Rainfall varies between years. Check the forecast, "
            << "monitor actual rainfall and prepare a backup water plan. "
            << "This historical comparison alone does not mean the crop "
            << "cannot grow.\n";
    }
    else {
        advice << "Recent rainfall was close to the four-season average. "
            << "ACTION: Keep monitoring rainfall; matching the past does "
            << "not guarantee suitable rain next season.\n";
    }

    // 5. HUMIDITY: explain historical difference without overstating it.
    advice << "\n5. HUMIDITY\n\n";
    if (points[3] == 0) {
        advice << "Recent humidity was " << humidity[3] << "%, compared with "
            << "a four-season average of " << meanHumidity << "%.\n";
        advice << "\nWHAT TO DO: Check local humidity, watch for leaf disease or "
            << "dry-air stress and seek advice if symptoms appear. A past "
            << "humidity difference alone does not rule out planting.\n";
    }
    else {
        advice << "Recent humidity was close to the historical average. "
            << "ACTION: Monitor crop health; this is NOT a prediction "
            << "of future humidity.\n";
    }

    // Finish with a single, clear recommendation that does not hide warnings.
    advice << "\nFINAL ADVICE\n\n";
    if (totalScore(points) < 8) {
        advice << "Your score is " << totalScore(points)
            << "/11: DO NOT PLANT under your current plan. Address the "
            << "problems above, then check the conditions and run "
            << "SmartCrop again.\n";
    }
    else if (availableWater < waterNeed[0]) {
        advice << "Your score is " << totalScore(points)
            << "/11: PLANT by the group's scoring rule. BUT the water "
            << "estimate is still below the crop's guide. Do not plant "
            << "until you have confirmed a reliable full-season water plan.\n";
    }
    else if (points[4] == 0) {
        advice << "Your score is " << totalScore(points)
            << "/11: PLANT by the group's scoring rule. BUT your soil pH "
            << "needs attention. Test the soil and agree on a safe plan "
            << "before planting.\n";
    }
    else {
        advice << "Your score is " << totalScore(points)
            << "/11: PLANT by the group's scoring rule. Your main checks "
            << "look encouraging. Check today's weather, soil and "
            << "water supply before planting.\n";
    }
    return advice.str();
}

void showPlantingDecision(int points[], double temp[], double rain[],
    double humidity[], double soilPH, double irrigation,
    double tempNeed[], double phNeed[], double waterNeed[]) {
    cout << "\n====================================================\n";
    cout << "                PLANTING RECOMMENDATION\n";
    cout << "====================================================\n\n";
    cout << "                " << plantingDecision(points) << "\n\n";
    cout << "  Total score : " << totalScore(points) << " / 11\n";
    cout << "  Threshold   : 8 / 11\n\n";
    cout << "----------------------------------------------------\n";
    cout << "               WHAT YOU SHOULD DO NEXT\n";
    cout << "----------------------------------------------------\n";
    printReadable(nextSteps(points, temp, rain, humidity, soilPH, irrigation,
        tempNeed, phNeed, waterNeed));
    cout << "\n----------------------------------------------------\n";
    cout << "  These results use past weather, not a guarantee.\n";
    cout << "  Check current conditions before planting.\n";
    cout << "----------------------------------------------------\n\n";
}


