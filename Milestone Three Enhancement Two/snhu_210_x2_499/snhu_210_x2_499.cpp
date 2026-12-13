#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <climits>
#include <limits>
#include <cctype>
using namespace std;


//global variables 
string fileNameLists = "ListOfList.txt";
vector<string> listLists;
bool listLoaded = false;

//functions 
void AddItemToSpecificList();
void PrintDashes();
void UpdateListofListVector();
void CheckListOfListCreated();
void CreateListsFromListOfLists();
void DisplayMenu();
void DisplayListOfList();
void DisplaySpecificGroceryList();
void AddNewListToListOfLists();
void DisplayHistogramOfItems();
void printItemsAlphabetically();


//Used to sort a specific list alphabetically
//first takes user input for which list you want to see alphabetically, then converts each line to lowercase 
//for easy comparison, then uses a loop to work through the current vector and add to it 
//based on where it goes alphabetically  
void printItemsAlphabetically() {
    UpdateListofListVector();
    vector<string> alphabeticalList;
    int userMenuSelection = 0;
    PrintDashes();
    DisplayListOfList();
    PrintDashes();
    cout << "Which list do you want to see printed alphabetically? ";
    cin >> userMenuSelection;
    cout << endl;


    //clears cin if invalid input
    if (!cin) {
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        cout << "Invalid selection." << endl;
        userMenuSelection = 0;
        return;
    }

    if (userMenuSelection <= listLists.size() && userMenuSelection > 0) {
        alphabeticalList.clear();
        cout << "You selected " << listLists[userMenuSelection - 1] << " list: " << endl;
        string menuSelection = listLists[userMenuSelection - 1] + ".txt";
        ifstream inputFile(menuSelection);
        if (inputFile.is_open()) {
            string currentLine;
            while (getline(inputFile, currentLine)) {
                //conver to lower case for easy comparison 
                // taken from https://www.geeksforgeeks.org/cpp/tolower-function-in-cpp/
                for (auto& x : currentLine) {
                    x = tolower(x);
                }
                bool wordInserted = false;
                for (int i = 0; i < alphabeticalList.size(); ++i) {
                    if (currentLine < alphabeticalList[i]){
                        alphabeticalList.insert(alphabeticalList.begin() + i, currentLine);
                        wordInserted = true;
                        break;
                    }
                }
                if (!wordInserted) {
                    alphabeticalList.push_back(currentLine);
                }
            }
            inputFile.close();
        }
        else {
            cout << "Unable to open list!" << endl;
        }
        userMenuSelection = 0;
    }
    else {
        cout << "Invalid selection." << endl;
    }
    for (int i = 0; i < alphabeticalList.size(); ++i) {
        cout << i + 1 << ") " << alphabeticalList[i] << endl;
    }
}

//Adds new lists to list of lists and creates new txt document when menu is loaded
void AddNewListToListOfLists() {
    string newList;
    UpdateListofListVector();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "What new list would you like to create? ";
    getline(cin, newList);

    if (listLists.size() > 0) {
        for (int i = 0; i < listLists.size(); ++i) {
            if (listLists[i] == newList) {
                cout << newList << " is already on list of lists!" << endl;
                return;
            }
        }
        ofstream inputFile(fileNameLists, ios::app);
        if (inputFile.is_open()) {
            inputFile << '\n' << newList;
            inputFile.close();
            cout << "Added " << newList << " to list of lists." << endl;
        }
        else {
            cout << "Unable to open list!" << endl;
        }
    }
    else {
        ofstream inputFile(fileNameLists, ios::app);
        if (inputFile.is_open()) {
            inputFile << newList;
            inputFile.close();
            cout << "Added " << newList << " to list of lists." << endl;
        }
        else {
            cout << "Unable to open list!" << endl;
        }
    }
}


//Reads each lists based off list of lists
//Checks vector for item on list, if it is add one to count, if its not adds new item with count 1
//Then runs through vecotr printing "*" for total count
void DisplayHistogramOfItems() {

    UpdateListofListVector();
    vector<string> itemsOnLists;
    vector<int> itemCounts;
    string currentItem;

    cout << "----------HISTOGRAM-----------" << endl;

    for (int i = 0; i < listLists.size(); ++i) {
        string currentList = listLists[i] + ".txt";
        ifstream inputFile(currentList);
        if (inputFile.is_open()) {
            while (getline(inputFile, currentItem)) {
                if (currentItem.empty()) {
                    continue;
                }
                bool itemAlreadyOnList = false;
                for (int j = 0; j < itemsOnLists.size(); ++j) {
                    if (itemsOnLists[j] == currentItem) {
                        itemCounts[j] = itemCounts[j] + 1;
                        itemAlreadyOnList = true;
                        break;
                    }
                }
                if (!itemAlreadyOnList) {
                    itemsOnLists.push_back(currentItem);
                    itemCounts.push_back(1);
                }
            }
            inputFile.close();
        }
        else {
            cout << "Unable to open list!" << endl;
        }
    }
    for (int i = 0; i < itemsOnLists.size(); ++i) {
        cout << itemsOnLists[i] << ": ";
        for (int j = 0; j < itemCounts[i]; ++j) {
            cout << "*";
        }
        cout << endl;
    }
}


void AddItemToSpecificList() {
    int userMenuSelection = 0;
    DisplayListOfList();
    cout << "Which list do you want to add an item too? ";
    cin >> userMenuSelection;
    cout << endl;

    //clears cin if invalid input
    if (!cin) {
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        cout << "Invalid selection." << endl;
        userMenuSelection = 0;
        return;
    }

    if (userMenuSelection <= listLists.size() && userMenuSelection > 0) {
        cout << "You selected " << listLists[userMenuSelection - 1] << " list: " << endl;
        string menuSelection = listLists[userMenuSelection - 1] + ".txt";
        ofstream inputFile(menuSelection, ios::app);
        string newItem = "Empty Item";

        //collect what item to add to list
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "What would you like to add to the " << listLists[userMenuSelection - 1] << " list? ";
        getline(cin, newItem);
        
        if (inputFile.is_open()) {
            inputFile << '\n' << newItem;
            inputFile.close();
            cout << "Added " << newItem << " to " << listLists[userMenuSelection - 1] << " list." << endl;
        }
        else {
            cout << "Unable to open list!" << endl;
        }
        userMenuSelection = 0;
    }
    else {
        cout << "Invalid selection." << endl;
    }
}


//used to display dashes for easier reading of menu
void PrintDashes() {
    cout << "------------------------------" << endl;
}


//updates list of lists vector based on what is on the word document
//clears vector, opens file, reads each line and adds to vector, then closes file
void UpdateListofListVector() {
    listLists.clear();
    ifstream inputFile(fileNameLists);
    if (inputFile.is_open()) { 
        string currentLine;
        while (getline(inputFile, currentLine)) {
            listLists.push_back(currentLine);
        }
        inputFile.close();
    }
}

//checks if list of lists is created and sends out error message if any issues
void CheckListOfListCreated() {
    ifstream inputFile(fileNameLists);
    if (inputFile.is_open()) {
        cout << "Current Lists Loaded." << endl;
        inputFile.close();
        listLoaded = true;
    }
    else {
        ofstream outputFile(fileNameLists);
        if (outputFile.is_open()) {
            cout << "Created new list of lists." << endl;
            outputFile.close();
        }
        else {
            cout << "Error creating new list." << endl;
        }
    }
}

//reads lists of lists and checks if each item is has a list, creats lists and lets user know
void CreateListsFromListOfLists() {
    UpdateListofListVector();
    if (listLists.size() > 0) {
        for (int i = 0; i < listLists.size(); ++i) {
            string currentFileList = listLists[i];
            ifstream inputFile(currentFileList + ".txt");
            if (inputFile.is_open()) {
                cout << "Current Lists Loaded." << endl;
                inputFile.close();
            }
            else {
                ofstream outputFile(currentFileList + ".txt");
                if (outputFile.is_open()) {
                    cout << "Created new list for " << currentFileList << endl;
                    outputFile.close();
                }
                else {
                    cout << "Error creating new list." << endl;
                }
            }
        }
    }
    else {
        cout << "List is empty!" << endl;
    }
}


//Displaymenu function 
void DisplayMenu() {
    cout << "List of lists loaded: ";
    CheckListOfListCreated();
    cout << "List Menu:" << endl;
    cout << "Option 1: Display List of Lists" << endl;
    cout << "Option 2: Display specific list" << endl;
    cout << "Option 3: Add item to specific list" << endl;
    cout << "Option 4: Add List to List of Lists" << endl;
    cout << "Option 5: Display Histogram of all items from lists" << endl;
    cout << "Option 6: Display all items alphabetically" << endl;
    cout << "Option 7: Exit the program" << endl;
}


//Display list of lists
//reads lists and displays each tracked list
void DisplayListOfList() {
    UpdateListofListVector();
    if (listLists.size() > 0) {
        for (int i = 0; i < listLists.size(); ++i) {
            cout << (i + 1) << ") " << listLists[i] << endl;
        }
    }
    else {
        cout << "List is empty!" << endl;
    }
}


//menu option if you want to see what is on one of the lists 
//collects user input and displays lists and what items are on that list
void DisplaySpecificGroceryList() {
    UpdateListofListVector();
    int userMenuSelection = 0;
    PrintDashes();
    DisplayListOfList();
    PrintDashes();
    cout << "Which list do you want to see? ";
    cin >> userMenuSelection;
    cout << endl;


    //clears cin if invalid input
    if (!cin) {
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        cout << "Invalid selection." << endl;
        userMenuSelection = 0;
        return;
    }

    if (userMenuSelection <= listLists.size()  && userMenuSelection > 0) {
        cout << "You selected " << listLists[userMenuSelection - 1] << " list: " << endl;
        string menuSelection = listLists[userMenuSelection - 1] + ".txt";
        ifstream inputFile(menuSelection);
        if (inputFile.is_open()) {
            string currentLine;
            int u = 1;
            while (getline(inputFile, currentLine)) {
                cout << u << ") " << currentLine << endl;
                u = u + 1;
            }
            inputFile.close();
        } 
        else {
            cout << "Unable to open list!" << endl;
        }

        userMenuSelection = 0;
    }
    else {
        cout << "Invalid selection." << endl;
    }
}

int main() {

    //initial variable 
    string userInputList = "Empty"; //intial input for user's slection
    int userMenuSelection = 0; //intial input for user's menu slection

    // loop while user does not select exit
    while (userMenuSelection != 7) {


        //display dashes and menu
        PrintDashes();
        DisplayMenu();
        PrintDashes();

        //collect users input 
        cout << "Please enter the number for the option you wish to choose: ";
        cin >> userMenuSelection;
        cout << endl;
        if (!cin) {
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            cout << "Invalid selection." << endl;
            userMenuSelection = 0;
            continue;
        }
        switch (userMenuSelection) {
        case 1:
            PrintDashes();
            DisplayListOfList();
            PrintDashes();
            break;
        case 2:
            CreateListsFromListOfLists();
            DisplaySpecificGroceryList();
            break;
        case 3:
            AddItemToSpecificList();
            break;
        case 4:
            AddNewListToListOfLists();
            break;
        case 5: 
            DisplayHistogramOfItems();
            break;
        case 6:
            printItemsAlphabetically();
            break;
        case 7:
            cout << "Thank You! Please come back soon!" << endl;
            break;
        default:
            cout << "Invalid selection." << endl;
            userMenuSelection = 0;
            break;
        }
    }
}
