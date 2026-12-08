#include <iostream>
#include <string>
using namespace std;

// Named constants for array sizes
const int DESTINATION_COUNT = 4;
const int ACTIVITY_COUNT = 5;

// Function declarations
void showMenu();

void showDestinations(const string destinationNames[],
    const int accommodationRate[],
    const int transportRate[],
    const int foodRate[]);

void showActivities(int destinationIndex,
    const string activityNames[],
    const int activityCost[][ACTIVITY_COUNT]);

int getValidInput(string message, int minimum, int maximum);
int getBudget();

int findIndex(const string names[], int size, string key);

int calculateAccommodation(int travellers, int days, int rate);
int calculateTransport(int travellers, int rate);
int calculateFood(int travellers, int days, int rate);

int selectActivities(int destinationIndex,
    const string activityNames[],
    const int activityCost[][ACTIVITY_COUNT],
    int selected[]);

void showTripSummary(const string destinationNames[],
    const string activityNames[],
    int destinationIndex, int travellers, int days,
    const int selected[],
    int accommodation, int transport,
    int food, int activities, int budget);

int main()
{
    // One-dimensional destination arrays
    const string destinationNames[DESTINATION_COUNT] = {
        "Murree", "Hunza", "Swat", "Naran"
    };

    const int accommodationRate[DESTINATION_COUNT] = {
        9000, 12000, 8000, 10000
    };

    const int transportRate[DESTINATION_COUNT] = {
        4000, 15000, 6000, 8000
    };

    const int foodRate[DESTINATION_COUNT] = {
        3000, 3000, 2000, 2500
    };

    // Activity names array
    const string activityNames[ACTIVITY_COUNT] = {
        "Sightseeing", "Hiking", "Boating", "Museum", "Adventure"
    };

    // Two-dimensional activity cost array
    const int activityCost[DESTINATION_COUNT][ACTIVITY_COUNT] = {
        {500, 1000, 800, 300, 1500},
        {700, 1200, 1500, 400, 2000},
        {400, 900, 1000, 350, 1800},
        {600, 1500, 1200, 300, 2200}
    };

    int choice;

    do
    {
        showMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        // Option 1: Plan a trip
        if (choice == 1)
        {
            showDestinations(destinationNames, accommodationRate,
                transportRate, foodRate);

            int destinationChoice = getValidInput(
                "Select destination (1-4): ", 1, 4);

            string destinationName =
                destinationNames[destinationChoice - 1];

            int destinationIndex = findIndex(
                destinationNames, DESTINATION_COUNT, destinationName);

            int travellers = getValidInput(
                "Enter number of travellers (1-10): ", 1, 10);

            int days = getValidInput(
                "Enter trip duration in days (1-30): ", 1, 30);

            showActivities(destinationIndex, activityNames, activityCost);

            // Array to store selected activities
            int selected[ACTIVITY_COUNT] = { 0 };

            int activityRate = selectActivities(
                destinationIndex, activityNames, activityCost, selected);

            int budget = getBudget();

            int accommodation = calculateAccommodation(
                travellers, days, accommodationRate[destinationIndex]);

            int transport = calculateTransport(
                travellers, transportRate[destinationIndex]);

            int food = calculateFood(
                travellers, days, foodRate[destinationIndex]);

            int activities = travellers * activityRate;

            showTripSummary(
                destinationNames, activityNames, destinationIndex,
                travellers, days, selected,
                accommodation, transport, food, activities, budget);
        }

        // Option 2: View available destinations
        else if (choice == 2)
        {
            showDestinations(destinationNames, accommodationRate,
                transportRate, foodRate);

            cout << "\nReturning to main menu...\n";
        }

        // Option 3: Look up activity cost
        else if (choice == 3)
        {
            string destinationInput;
            string activityInput;

            cout << "\n========== LOOK UP ACTIVITY COST ==========\n";

            cout << "Enter destination name: ";
            cin >> destinationInput;

            cout << "Enter activity name: ";
            cin >> activityInput;

            // Linear search for destination and activity
            int destinationIndex = findIndex(
                destinationNames, DESTINATION_COUNT, destinationInput);

            int activityIndex = findIndex(
                activityNames, ACTIVITY_COUNT, activityInput);

            // Display search results
            if (destinationIndex == -1)
            {
                cout << "\nDestination not found.\n";
            }

            if (activityIndex == -1)
            {
                cout << "\nActivity not found.\n";
            }

            if (destinationIndex != -1 && activityIndex != -1)
            {
                cout << "\nDestination: " << destinationNames[destinationIndex];

                cout << "\nActivity: " << activityNames[activityIndex];

                cout << "\nActivity Cost per person: PKR "
                    << activityCost[destinationIndex][activityIndex]
                    << endl;
            }
        }

        // Option 4: Exit
        else if (choice == 4)
        {
            cout << "\nGoodbye!\n";
        }

        // Invalid menu choice
        else
        {
            cout << "\nInvalid choice! Please select again.\n";
        }

    } while (choice != 4);

    return 0;
}

// Display main menu
void showMenu()
{
    cout << "\n====================================\n";
    cout << "       SMART TRAVEL PLANNER\n";
    cout << "====================================\n";
    cout << "1. Plan a Trip\n";
    cout << "2. View Available Destinations\n";
    cout << "3. Look up activity cost\n";
    cout << "4. Exit\n";
    cout << "====================================\n";
}

// Display all destinations and their rates using a loop
void showDestinations(const string destinationNames[],
    const int accommodationRate[],
    const int transportRate[],
    const int foodRate[])
{
    cout << "\n========== AVAILABLE DESTINATIONS ==========\n";

    for (int i = 0; i < DESTINATION_COUNT; i++)
    {
        cout << "\n" << i + 1 << ". " << destinationNames[i];

        cout << "\n   Accommodation: PKR "
            << accommodationRate[i];

        cout << "\n   Transport: PKR "
            << transportRate[i];

        cout << "\n   Food: PKR "
            << foodRate[i] << endl;
    }
}

// Display activities and their prices for selected destination
void showActivities(int destinationIndex,
    const string activityNames[],
    const int activityCost[][ACTIVITY_COUNT])
{
    cout << "\n========== AVAILABLE ACTIVITIES ==========\n";

    for (int i = 0; i < ACTIVITY_COUNT; i++)
    {
        cout << i + 1 << ". " << activityNames[i]
            << " - PKR " << activityCost[destinationIndex][i]
            << endl;
    }

    cout << "\nEnter 1-5 to select an activity.\n";
    cout << "Enter 0 to finish activity selection.\n";
}

// Get valid input within the given range
int getValidInput(string message, int minimum, int maximum)
{
    int value;

    do
    {
        cout << message;
        cin >> value;

        if (value < minimum || value > maximum)
        {
            cout << "Invalid input! Please enter again.\n";
        }

    } while (value < minimum || value > maximum);

    return value;
}

// Get positive budget
int getBudget()
{
    int budget;

    do
    {
        cout << "\nEnter your budget (PKR): ";
        cin >> budget;

        if (budget <= 0)
        {
            cout << "Invalid budget! Enter an amount greater than 0.\n";
        }

    } while (budget <= 0);

    return budget;
}

// Linear search function for destination and activity names
int findIndex(const string names[], int size, string key)
{
    for (int i = 0; i < size; i++)
    {
        if (names[i] == key)
        {
            return i;
        }
    }

    return -1;
}

// Calculate accommodation cost
int calculateAccommodation(int travellers, int days, int rate)
{
    int rooms = (travellers + 1) / 2;
    int nights = days - 1;

    return rooms * nights * rate;
}

// Calculate transport cost
int calculateTransport(int travellers, int rate)
{
    return travellers * rate;
}

// Calculate food cost
int calculateFood(int travellers, int days, int rate)
{
    return travellers * days * rate;
}

// Select activities and calculate their total per-person cost
int selectActivities(int destinationIndex,
    const string activityNames[],
    const int activityCost[][ACTIVITY_COUNT],
    int selected[])
{
    int choice;

    do
    {
        choice = getValidInput(
            "\nSelect activity (0 to finish): ", 0, ACTIVITY_COUNT);

        if (choice != 0)
        {
            string activityName = activityNames[choice - 1];

            int activityIndex = findIndex(
                activityNames, ACTIVITY_COUNT, activityName);

            if (selected[activityIndex] == 1)
            {
                cout << "This activity is already selected! Try another.\n";
            }

            else
            {
                selected[activityIndex] = 1;

                cout << activityNames[activityIndex]
                    << " added successfully.\n";
            }
        }

    } while (choice != 0);

    // Calculate total activity cost per person using a loop
    int totalPrice = 0;

    for (int i = 0; i < ACTIVITY_COUNT; i++)
    {
        if (selected[i] == 1)
        {
            totalPrice = totalPrice + activityCost[destinationIndex][i];
        }
    }

    return totalPrice;
}

// Display trip summary and budget status
void showTripSummary(const string destinationNames[],
    const string activityNames[],
    int destinationIndex, int travellers, int days,
    const int selected[],
    int accommodation, int transport,
    int food, int activities, int budget)
{
    int total = accommodation + transport + food + activities;

    cout << "\n====================================\n";
    cout << "           TRIP SUMMARY\n";
    cout << "====================================\n";

    cout << "Destination: " << destinationNames[destinationIndex] << endl;
    cout << "Number of Travellers: " << travellers << endl;
    cout << "Duration: " << days << " days\n";

    cout << "\nSelected Activities:\n";

    int anySelected = 0;

    for (int i = 0; i < ACTIVITY_COUNT; i++)
    {
        if (selected[i] == 1)
        {
            cout << "- " << activityNames[i] << endl;
            anySelected = 1;
        }
    }

    if (anySelected == 0)
    {
        cout << "None\n";
    }

    cout << "\n========== COST BREAKDOWN ==========\n";

    cout << "Accommodation: PKR " << accommodation << endl;
    cout << "Transport:     PKR " << transport << endl;
    cout << "Food:          PKR " << food << endl;
    cout << "Activities:    PKR " << activities << endl;

    cout << "------------------------------------\n";

    cout << "Total Estimated Cost: PKR " << total << endl;

    cout << "\nEntered Budget: PKR " << budget << endl;

    if (total <= budget)
    {
        cout << "WITHIN BUDGET - remaining PKR "
            << budget - total << endl;
    }

    else
    {
        cout << "OVER BUDGET - exceeded by PKR "
            << total - budget << endl;
    }

    cout << "====================================\n";
}