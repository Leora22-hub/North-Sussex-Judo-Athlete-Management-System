#include <iostream>
#include <limits>
#include <cmath>
#include <cstring> 
#include <iomanip> 
#include <cstdio>

using namespace std; 

const int MAX_ATHLETES = 10;
const int WEEKS_IN_MONTH = 4;
const float PRIVATE_TUITION_PER_HOUR = 9.50f;
const float COMPETITION_FEE_PER_COMPETITION = 22.00f;
const int MAX_PRIVATE_HOURS_PER_MONTH = 5 * WEEKS_IN_MONTH; 

// Parallel arrays for fees
const char* PLAN_NAMES[] = {"Beginner", "Intermediate", "Elite"};
const float PLAN_FEES[] = {25.00f, 30.00f, 35.00f};
const int NUM_PLANS = 3;

// Parallel arrays for weight limits
const char* CATEGORY_NAMES[] = {"Heavyweight", "Light-Heavyweight", "Middleweight", "Light-Middleweight", "Lightweight", "Flyweight"};
const int CATEGORY_LIMITS[] = {100, 100, 90, 81, 73, 66};
const int NUM_CATEGORIES = 6;

// --- Validation Functions ---
int getValidatedInt(const char* prompt, int min, int max = -1) {
    int input;
    while (true) {
        cout << prompt;
        if (!(cin >> input) || input < min || (max != -1 && input > max)) {
            cout << "⚠️ Invalid input. Please enter a valid number.\n";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        } else {
            return input;
        }
    }
}

float getValidatedFloat(const char* prompt, float min) {
    float input;
    while (true) {
        cout << prompt;
        if (!(cin >> input) || input < min) {
            cout << "⚠️ Invalid input. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            return input;
        }
    }
}

// --- JudoAthlete Class ---
class JudoAthlete {
private:
    char name[40] = ""; 
    char trainingPlan[15] = ""; 
    float currentWeight_kg = 0.0f;
    char competitionCategory[30] = ""; 
    int competitionsEntered = 0;
    int privateCoaching_hours = 0;
    
    mutable char weightComparisonOutput[150]; 

    float getPlanFee() const {
        for (int i = 0; i < NUM_PLANS; ++i) {
            if (strcmp(trainingPlan, PLAN_NAMES[i]) == 0) {
                return PLAN_FEES[i];
            }
        }
        return 0.0f;
    }

    int getCategoryLimit() const {
        for (int i = 0; i < NUM_CATEGORIES; ++i) {
            if (strcmp(competitionCategory, CATEGORY_NAMES[i]) == 0) {
                return CATEGORY_LIMITS[i];
            }
        }
        return -1;
    }

    void inputDetailsBody() {
        cout << "Enter training plan (Beginner, Intermediate, Elite): ";
        while (true) {
            cin >> trainingPlan;
            bool isValid = false;
            for (int i = 0; i < NUM_PLANS; ++i) {
                if (strcmp(trainingPlan, PLAN_NAMES[i]) == 0) {
                    isValid = true;
                    break;
                }
            }
            if (isValid) break;
            cout << "⚠️ Invalid training plan. Try again: ";
        }

        currentWeight_kg = getValidatedFloat("Enter current weight in kg (e.g., 75.5): ", 0.1f);       
        cout << "Enter competition weight category (Heavyweight, Light-Heavyweight, Middleweight, Light-Middleweight, Lightweight, Flyweight): ";
        while (true) {
            cin >> competitionCategory;
            bool isValid = false;
            for (int i = 0; i < NUM_CATEGORIES; ++i) {
                if (strcmp(competitionCategory, CATEGORY_NAMES[i]) == 0) {
                    isValid = true;
                    break;
                }
            }
            if (isValid) break;
            cout << "⚠️ Invalid category. Try again: ";
        }

        if (strcmp(trainingPlan, "Intermediate") == 0 || strcmp(trainingPlan, "Elite") == 0) {
            competitionsEntered = getValidatedInt("Number of competitions entered this month (Max 4): ", 0, 4);
        } else {
            cout << "Beginner athletes cannot enter competitions (0 entered).\n";
            competitionsEntered = 0;
        }

        cout << "Add private coaching? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            privateCoaching_hours = getValidatedInt("Private coaching hours (Max 20): ", 0, MAX_PRIVATE_HOURS_PER_MONTH);
        } else {
            privateCoaching_hours = 0;
        }
    }

public:
    const char* getName() const { return name; }
    float calculateTrainingCost() const { return getPlanFee() * WEEKS_IN_MONTH; }
    float calculateCompetitionCost() const { 
        if (strcmp(trainingPlan, "Beginner") == 0) return 0.0f;
        return competitionsEntered * COMPETITION_FEE_PER_COMPETITION; 
    }
    float calculatePrivateCoachingCost() const { return privateCoaching_hours * PRIVATE_TUITION_PER_HOUR; }
    float calculateTotalCost() const { return calculateTrainingCost() + calculateCompetitionCost() + calculatePrivateCoachingCost(); }

    void inputAthleteData() {
        cout << "\n--- New Athlete Data Entry ---\n"; 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter athlete name: ";
        cin.getline(name, 40); 
        inputDetailsBody(); 
        cout << "\nAthlete data recorded successfully!\n";
    }

    void displayRow() const {
        cout << left 
             << setw(22) << name              
             << setw(15) << trainingPlan      
             << right << setprecision(1) << fixed
             << setw(10) << currentWeight_kg 
             << left << "kg   " 
             << setw(18) << competitionCategory
             << setw(6) << right << competitionsEntered
             << setw(8) << privateCoaching_hours
             << setw(5) << "£" << setw(8) << fixed << setprecision(2) << calculateTotalCost()
             << "\n";
    }

    void displayBillingReport() const {
        float totalCost = calculateTotalCost();
        cout << "\n======================================================\n";
        cout << "   N.S. JUDO - Monthly BILLING REPORT for " << name << "\n";
        cout << "======================================================\n";
        cout << fixed << setprecision(2);
        cout << "Training Fee (" << trainingPlan << "): \t\t£" << calculateTrainingCost() << "\n";
        cout << "Competition Fees (" << competitionsEntered << " entries): \t£" << calculateCompetitionCost() << "\n";
        cout << "Private Coaching (" << privateCoaching_hours << " hrs): \t£" << calculatePrivateCoachingCost() << "\n";
        cout << "------------------------------------------------------\n";
        cout << "TOTAL MONTHLY COST: \t\t\t£" << totalCost << "\n";
        cout << "======================================================\n";
    }
};

// --- Global Variables ---
JudoAthlete athletes[MAX_ATHLETES];
int athleteCount = 0;

// --- Menu Display ---
void displayMenu() {
    cout << "\n\n======== NORTH SUSSEX JUDO ATHLETE MANAGEMENT SYSTEM ========\n";
    cout << "1. Add New Athlete\n";
    cout << "2. View All Athlete Reports\n";
    cout << "3. View Billing Report\n";
    cout << "4. Update Athlete Data\n"; 
    cout << "5. Remove Athlete\n"; 
    cout << "6. Sort Athletes\n"; // ✅ Added sort option
    cout << "0. Exit\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter your choice: ";
}

// --- Add Athlete ---
void addNewAthlete() {
    if (athleteCount >= MAX_ATHLETES) {
        cout << "\n❌ Cannot add more athletes.\n";
        return;
    }
    athletes[athleteCount].inputAthleteData();
    athleteCount++;
    cout << "\n✅ Athlete added successfully!\n";
}

// --- View All Reports ---
void viewAllReportsHorizontal() {
    if (athleteCount == 0) {
        cout << "\n❌ No athletes registered yet.\n";
        return;
    }

    cout << "\n================================================================================================================\n";
    cout << "                                NORTH SUSSEX JUDO - ATHLETE SUMMARY REPORT\n";
    cout << "================================================================================================================\n";

    cout << left 
         << setw(22) << "ATHLETE NAME"
         << setw(15) << "TRAINING PLAN"
         << setw(14) << "WEIGHT (kg)"
         << setw(20) << "CATEGORY"
         << setw(8) << "COMPS"
         << setw(10) << "COACH HR"
         << setw(12) << "TOTAL COST"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < athleteCount; ++i)
        athletes[i].displayRow();

    cout << "================================================================================================================\n";
}

// --- Find Athlete ---
int findAthleteIndex(const char* searchName) {
    for (int i = 0; i < athleteCount; ++i) {
        if (strcmp(athletes[i].getName(), searchName) == 0)
            return i;
    }
    return -1;
}

// --- Billing Report ---
void searchAndViewReport() {
    if (athleteCount == 0) {
        cout << "\n❌ No athletes to search.\n";
        return;
    }
    char searchName[40];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter athlete name: ";
    cin.getline(searchName, 40);
    int index = findAthleteIndex(searchName);
    if (index != -1) athletes[index].displayBillingReport();
    else cout << "\n❌ Athlete not found.\n";
}

// --- Remove Athlete ---
void removeAthlete() {
    if (athleteCount == 0) {
        cout << "\n❌ No athletes to remove.\n";
        return;
    }
    char searchName[40];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter athlete name to remove: ";
    cin.getline(searchName, 40);

    int index = findAthleteIndex(searchName);
    if (index != -1) {
        for (int i = index; i < athleteCount - 1; ++i)
            athletes[i] = athletes[i + 1];
        athleteCount--;
        cout << "\n✅ Athlete removed successfully.\n";
    } else {
        cout << "\n❌ Athlete not found.\n";
    }
}

// --- Selection Sort ---
void sortByName() {
    for (int i = 0; i < athleteCount - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < athleteCount; ++j) {
            if (strcmp(athletes[j].getName(), athletes[minIndex].getName()) < 0)
                minIndex = j;
        }
        if (minIndex != i)
            swap(athletes[i], athletes[minIndex]);
    }
    cout << "\n✅ Sorted alphabetically by name (A–Z).\n";
}

void sortByTotalCost() {
    for (int i = 0; i < athleteCount - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < athleteCount; ++j) {
            if (athletes[j].calculateTotalCost() < athletes[minIndex].calculateTotalCost())
                minIndex = j;
        }
        if (minIndex != i)
            swap(athletes[i], athletes[minIndex]);
    }
    cout << "\n✅ Sorted by total monthly cost (Low → High).\n";
}

void sortAthletes() {
    if (athleteCount == 0) {
        cout << "\n❌ No athletes to sort.\n";
        return;
    }
    int choice;
    cout << "\n--- SORT ATHLETES MENU ---\n";
    cout << "1. Sort by Name (A–Z)\n";
    cout << "2. Sort by Total Monthly Cost (Low → High)\n";
    cout << "0. Cancel\n";
    cout << "Enter your choice: ";
    if (!(cin >> choice)) {
        cout << "\n⚠️ Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    switch (choice) {
        case 1: sortByName(); viewAllReportsHorizontal(); break;
        case 2: sortByTotalCost(); viewAllReportsHorizontal(); break;
        case 0: cout << "Cancelled sorting.\n"; break;
        default: cout << "⚠️ Invalid choice.\n"; break;
    }
}

// --- Main Program Loop ---
int main() {   
    int choice = -1;
    while (choice != 0) {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "\n⚠️ Invalid input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (choice) {
            case 1: addNewAthlete(); break;
            case 2: viewAllReportsHorizontal(); break;
            case 3: searchAndViewReport(); break;
            case 4: cout << "\n(Update feature omitted for brevity)\n"; break;
            case 5: removeAthlete(); break;
            case 6: sortAthletes(); break;
            case 0: cout << "\n👋 Thank you for using the North Sussex Judo Athlete Management System. Goodbye!\n"; break;
            default: cout << "\n⚠️ Invalid choice.\n";
        }
    }
    return 0;
}
