#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


void pressAnyKey() {
    cout << "\nPress any key to continue...";
    cin.ignore();
    cin.get();
}

class ComputerComponent {
private:
    string id;
    string itemName;
    int quantity;
    string status;

public:
    ComputerComponent() : quantity(0), status("GOOD") {}
    
    ComputerComponent(string id, string itemName, int quantity, string status) {
        this->id = id;
        this->itemName = itemName;
        this->quantity = quantity;
        this->status = status;
    }
    
    string getId() const { return id; }
    string getItemName() const { return itemName; }
    int getQuantity() const { return quantity; }
    string getStatus() const { return status; }
    
    void setItemName(string newName) { itemName = newName; }
    void setQuantity(int newQty) { quantity = newQty; }
    void setStatus(string newStatus) { status = newStatus; }
    
    void display() const {
        cout << "| " << left << setw(13) << id 
             << "| " << setw(28) << itemName 
             << "| " << setw(6) << quantity 
             << "| " << setw(10) << status << " |" << endl;
    }
    
    string toString() const {
        return id + "|" + itemName + "|" + to_string(quantity) + "|" + status;
    }
    
    static ComputerComponent fromString(const string& line) {
        stringstream ss(line);
        string id, itemName, status, qtyStr;
        
        getline(ss, id, '|');
        getline(ss, itemName, '|');
        getline(ss, qtyStr, '|');
        getline(ss, status, '|');
        
        int quantity = stoi(qtyStr);
        return ComputerComponent(id, itemName, quantity, status);
    }
};

class Database {
private:
    vector<ComputerComponent> components;
    string filename;
    
    string generateId(int row, int col) {
        int rowNum = row + 1;
        int colNum = col + 1;
        
        
        stringstream ss;
        ss << "RW-" << setfill('0') << setw(2) << rowNum 
           << "-" << setfill('0') << setw(2) << colNum;
        
        return ss.str();
    }
    
    void parseId(const string& id, int& row, int& col) {
        size_t firstDash = id.find('-');
        size_t secondDash = id.find('-', firstDash + 1);
        
        if (firstDash != string::npos && secondDash != string::npos) {
            string rowStr = id.substr(firstDash + 1, 2);
            string colStr = id.substr(secondDash + 1, 2);
            
            try {
                row = stoi(rowStr);
                col = stoi(colStr);
            } catch (...) {
                row = 0;
                col = 0;
            }
        } else {
            row = 0;
            col = 0;
        }
    }
    
    void printHeader(const string& title) {
        cout << "\n" << string(80, '=') << endl;
        cout << "|" << setw(78) << right << title << " |" << endl;
        cout << string(80, '=') << endl;
    }
    
    void printTableHeader() {
        cout << "+---------------+--------------------------------+--------+------------+" << endl;
        cout << "| " << left << setw(13) << "ID" 
             << "| " << setw(30) << "ITEM NAME" 
             << "| " << setw(6) << "QTY" 
             << "| " << setw(10) << "STATUS" << " |" << endl;
        cout << "+---------------+--------------------------------+--------+------------+" << endl;
    }
    
    void printFooter(int count) {
        cout << "+---------------+--------------------------------+--------+------------+" << endl;
        cout << "| Total Items: " << left << setw(63) << count << " |" << endl;
        cout << "+--------------------------------------------------------------------------------+" << endl;
    }
    
public:
    Database(const string& fname) : filename(fname) {
        loadFromFile();
    }
    
    void initializeSampleData() {
        components.clear();
        
       
        string keyboards[5] = {
            "LED MONITOR", "KEY BOARD", "MOUSE", 
            "ESYSTEM UNIT", "POWER SUPPLY"
        };
        
        
        string mice[5] = {
             "LED MONITOR", "KEY BOARD", "MOUSE", 
            "ESYSTEM UNIT", "POWER SUPPLY"
        };
        
       
        string monitors[5] = {
             "LED MONITOR", "KEY BOARD", "MOUSE", 
            "ESYSTEM UNIT", "POWER SUPPLY"
        };
        
        
        string systemUnits[5] = {
             "LED MONITOR", "KEY BOARD", "MOUSE", 
            "ESYSTEM UNIT", "POWER SUPPLY"
        };
        
       
        string powerSupplies[5] = {
          "LED MONITOR", "KEY BOARD", "MOUSE", 
            "ESYSTEM UNIT", "POWER SUPPLY"
        };
        
  
        for (int col = 0; col < 5; col++) {
            string id = generateId(0, col);
            int qty = (rand() % 10) + 1;
            components.push_back(ComputerComponent(id, keyboards[col], qty, "GOOD"));
        }
        
        
        for (int col = 0; col < 5; col++) {
            string id = generateId(1, col);
            int qty = (rand() % 10) + 1;
            components.push_back(ComputerComponent(id, mice[col], qty, "GOOD"));
        }
        
    
        for (int col = 0; col < 5; col++) {
            string id = generateId(2, col);
            int qty = (rand() % 10) + 1;
            components.push_back(ComputerComponent(id, monitors[col], qty, "GOOD"));
        }
        
      
        for (int col = 0; col < 5; col++) {
            string id = generateId(3, col);
            int qty = (rand() % 10) + 1;
            components.push_back(ComputerComponent(id, systemUnits[col], qty, "GOOD"));
        }
        
      
        for (int col = 0; col < 5; col++) {
            string id = generateId(4, col);
            int qty = (rand() % 10) + 1;
            components.push_back(ComputerComponent(id, powerSupplies[col], qty, "GOOD"));
        }
    }
    
    void loadFromFile() {
        ifstream file(filename);
        if (file.is_open()) {
            string line;
            components.clear();
            while (getline(file, line)) {
                if (!line.empty() && line[0] != '#') {
                    components.push_back(ComputerComponent::fromString(line));
                }
            }
            file.close();
        } else {
            initializeSampleData();
            saveToFile();
        }
    }
    
    void saveToFile() {
        ofstream file(filename);
        if (file.is_open()) {
            file << "# COMLAB 1 INVENTORY DATABASE" << endl;
            file << "# Format: ID|Item Name|Quantity|Status" << endl;
            file << "# ID Format: RW-ROW-COLUMN (e.g., RW-01-01 = Row 1, Column 1)" << endl;
            file << "# Rows: 1=Keyboards, 2=Mice, 3=Monitors, 4=System Units, 5=Power Supplies" << endl;
            file << "# Each row has 5 items (Columns 1-5)" << endl;
            file << "# Total: 25 items" << endl;
            file << "# ======================================" << endl;
            
            for (const auto& comp : components) {
                file << comp.toString() << endl;
            }
            file.close();
        }
    }
    
    void displayAll() {
        clearScreen();
        printHeader("COMLAB 1 INVENTORY DATABASE - 25 ITEMS (5 ROWS x 5 COLUMNS)");
        
      
        cout << "\n|==================== ROW 1:  (RW-01-01 to RW-01-05) ====================|" << endl;
        printTableHeader();
        for (int i = 0; i < 5; i++) {
            components[i].display();
        }
        printFooter(5);
        
       
        cout << "\n|======================= ROW 2:  (RW-02-01 to RW-02-05) =======================|" << endl;
        printTableHeader();
        for (int i = 5; i < 10; i++) {
            components[i].display();
        }
        printFooter(5);
        
     
        cout << "\n|===================== ROW 3:  (RW-03-01 to RW-03-05) =====================|" << endl;
        printTableHeader();
        for (int i = 10; i < 15; i++) {
            components[i].display();
        }
        printFooter(5);
        
    
        cout << "\n|================== ROW 4:  (RW-04-01 to RW-04-05) ===================|" << endl;
        printTableHeader();
        for (int i = 15; i < 20; i++) {
            components[i].display();
        }
        printFooter(5);
        
       
        cout << "\n|================ ROW 5:  (RW-05-01 to RW-05-05) ==================|" << endl;
        printTableHeader();
        for (int i = 20; i < 25; i++) {
            components[i].display();
        }
        printFooter(5);
        
        cout << "\n" << string(80, '=') << endl;
        cout << "| TOTAL COMPONENTS: " << left << setw(62) << components.size() << " |" << endl;
        cout << "| DATA FILE: " << left << setw(63) << filename << " |" << endl;
        cout << string(80, '=') << endl;
        
        pressAnyKey();
    }
    
    void displayByRowAndColumn() {
        clearScreen();
        printHeader("COMPONENT GRID VIEW (5 ROWS x 5 COLUMNS)");
        
        string gridId[5][5];
        string gridName[5][5];
        int gridQty[5][5];
        string gridStatus[5][5];
        
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                gridId[i][j] = "";
                gridName[i][j] = "";
                gridQty[i][j] = 0;
                gridStatus[i][j] = "";
            }
        }
        
        for (const auto& comp : components) {
            string id = comp.getId();
            int row = 0, col = 0;
            parseId(id, row, col);
            
            if (row >= 1 && row <= 5 && col >= 1 && col <= 5) {
                gridId[row-1][col-1] = id;
                gridName[row-1][col-1] = comp.getItemName();
                gridQty[row-1][col-1] = comp.getQuantity();
                gridStatus[row-1][col-1] = comp.getStatus();
            }
        }
        
        string rowNames[5] = {"KEYBOARDS", "MICE", "MONITORS", "SYSTEM UNITS", "POWER SUPPLIES"};
        
        for (int i = 0; i < 5; i++) {
            cout << "\n" << string(80, '=') << endl;
            cout << "| ROW " << (i+1) << ": " << rowNames[i] << string(60 - rowNames[i].length(), ' ') << " |" << endl;
            cout << string(80, '=') << endl;
            
            cout << "+----------+--------------------------------+-------+----------+" << endl;
            cout << "| COLUMN   | ITEM NAME                      | QTY   | STATUS   |" << endl;
            cout << "+----------+--------------------------------+-------+----------+" << endl;
            
            for (int j = 0; j < 5; j++) {
                if (!gridId[i][j].empty()) {
                    cout << "| COL " << setw(2) << (j+1) << "    | " << left << setw(30) << gridName[i][j].substr(0, 30)
                         << "| " << setw(5) << gridQty[i][j] << " | " << setw(8) << gridStatus[i][j] << " |" << endl;
                    cout << "| ID: " << left << setw(44) << gridId[i][j] << "|       |          |" << endl;
                } else {
                    cout << "| COL " << setw(2) << (j+1) << "    | " << left << setw(30) << "[EMPTY]"
                         << "|       |          |" << endl;
                }
                cout << "+----------+--------------------------------+-------+----------+" << endl;
            }
        }
        
        cout << "\n" << string(80, '=') << endl;
        cout << "| TOTAL ITEMS DISPLAYED: " << left << setw(58) << components.size() << " |" << endl;
        cout << string(80, '=') << endl;
        
        pressAnyKey();
    }
    
    void addComponent() {
        clearScreen();
        printHeader("ADD NEW COMPONENT");
        
        string itemName, status;
        int quantity, row, col;
        
        cout << "\n| Select Row (Category):" << endl;
        cout << "| 1. Keyboard (Row 01)" << endl;
        cout << "| 2. Mouse (Row 02)" << endl;
        cout << "| 3. Monitor (Row 03)" << endl;
        cout << "| 4. System Unit (Row 04)" << endl;
        cout << "| 5. Power Supply (Row 05)" << endl;
        cout << "| Enter row number (1-5): ";
        cin >> row;
        
        cout << "| Select Column Position (1-5): ";
        cin >> col;
        
        bool positionTaken = false;
        for (const auto& comp : components) {
            int existingRow, existingCol;
            parseId(comp.getId(), existingRow, existingCol);
            if (existingRow == row && existingCol == col) {
                positionTaken = true;
                break;
            }
        }
        
        if (positionTaken) {
            cout << "\n| [WARNING] Position Row " << row << ", Column " << col << " is already occupied!" << endl;
            cout << "| Please delete the existing component first or choose a different position." << endl;
            cout << string(80, '=') << endl;
            pressAnyKey();
            return;
        }
        
        cin.ignore();
        cout << "| Enter Item Name: ";
        getline(cin, itemName);
        cout << "| Enter Quantity: ";
        cin >> quantity;
        cin.ignore();
        cout << "| Enter Status (GOOD/DAMAGED/REPAIR): ";
        getline(cin, status);
        
        string id = generateId(row - 1, col - 1);
        components.push_back(ComputerComponent(id, itemName, quantity, status));
        saveToFile();
        
        cout << "\n| [SUCCESS] Component added successfully!" << endl;
        cout << "| ID: " << id << " (Row " << row << ", Column " << col << ")" << endl;
        cout << string(80, '=') << endl;
        
        pressAnyKey();
    }
    
    void updateComponent() {
        clearScreen();
        printHeader("UPDATE COMPONENT");
        
        string id;
        cout << "\n| Enter ID to update (e.g., RW-01-01, RW-02-03, etc.): ";
        cin >> id;
        
        bool found = false;
        for (auto& comp : components) {
            if (comp.getId() == id) {
                found = true;
                cout << "\n| Current details:" << endl;
                printTableHeader();
                comp.display();
                printFooter(1);
                
                string itemName, status;
                int quantity;
                cin.ignore();
                cout << "\n| Enter new details:" << endl;
                cout << "| New Item Name: ";
                getline(cin, itemName);
                cout << "| New Quantity: ";
                cin >> quantity;
                cin.ignore();
                cout << "| New Status (GOOD/DAMAGED/REPAIR): ";
                getline(cin, status);
                
                comp.setItemName(itemName);
                comp.setQuantity(quantity);
                comp.setStatus(status);
                
                saveToFile();
                cout << "\n| [SUCCESS] Component updated successfully!" << endl;
                cout << string(80, '=') << endl;
                break;
            }
        }
        
        if (!found) {
            cout << "\n| [ERROR] Component with ID " << id << " not found!" << endl;
            cout << string(80, '=') << endl;
        }
        
        pressAnyKey();
    }
    
    void deleteComponent() {
        clearScreen();
        printHeader("DELETE COMPONENT");
        
        string id;
        cout << "\n| Enter ID to delete (e.g., RW-01-01, RW-02-03, etc.): ";
        cin >> id;
        
        bool found = false;
        for (auto it = components.begin(); it != components.end(); ++it) {
            if (it->getId() == id) {
                found = true;
                cout << "\n| Component to delete:" << endl;
                printTableHeader();
                it->display();
                printFooter(1);
                cout << "\n| Are you sure? (y/n): ";
                char confirm;
                cin >> confirm;
                if (confirm == 'y' || confirm == 'Y') {
                    components.erase(it);
                    saveToFile();
                    cout << "\n| [SUCCESS] Component deleted successfully!" << endl;
                } else {
                    cout << "\n| Deletion cancelled." << endl;
                }
                cout << string(80, '=') << endl;
                break;
            }
        }
        
        if (!found) {
            cout << "\n| [ERROR] Component with ID " << id << " not found!" << endl;
            cout << string(80, '=') << endl;
        }
        
        pressAnyKey();
    }
    
    void searchComponent() {
        clearScreen();
        printHeader("SEARCH COMPONENT");
        
        string searchTerm;
        cout << "\n| Enter ID or Item Name to search: ";
        cin.ignore();
        getline(cin, searchTerm);
        
        bool found = false;
        cout << "\n| Search Results:" << endl;
        printTableHeader();
        
        for (const auto& comp : components) {
            if (comp.getId().find(searchTerm) != string::npos || 
                comp.getItemName().find(searchTerm) != string::npos) {
                comp.display();
                found = true;
            }
        }
        
        if (!found) {
            cout << "| No matching components found!" << endl;
        }
        
        printFooter(found ? 1 : 0);
        pressAnyKey();
    }
};

int main() {
    srand(time(NULL));
    
    Database db("comlab1_database.txt");
    int choice;
    
    do {
        clearScreen();
        
        cout << "\n" << string(80, '=') << endl;
        cout << "|" << setw(78) << right << "WELCOME TO COMLAB 1 INVENTORY SYSTEM" << " |" << endl;
        cout << string(80, '=') << endl;
        
        cout << "\n| DATABASE STRUCTURE: 5 ROWS x 5 COLUMNS = 25 ITEMS" << endl;
        cout << "|" << string(78, '-') << "|" << endl;
        cout << "| ROW 1: Keyboards      (RW-01-01 to RW-01-05)" << endl;
        cout << "| ROW 2: Mice           (RW-02-01 to RW-02-05)" << endl;
        cout << "| ROW 3: Monitors       (RW-03-01 to RW-03-05)" << endl;
        cout << "| ROW 4: System Units   (RW-04-01 to RW-04-05)" << endl;
        cout << "| ROW 5: Power Supplies (RW-05-01 to RW-05-05)" << endl;
        cout << "|" << string(78, '-') << "|" << endl;
        cout << "| ID Format: RW-ROW-COLUMN (e.g., RW-01-01 = Row 1, Column 1)" << endl;
        cout << "| Data File: comlab1_database.txt (opens in Notepad)" << endl;
        cout << string(80, '=') << endl;
        
        cout << "\n|====================== MAIN MENU ======================|" << endl;
        cout << "|                                                       |" << endl;
        cout << "|  1. Display All Components (25 items by rows)       |" << endl;
        cout << "|  2. Display Grid View (5x5 Matrix)                  |" << endl;
        cout << "|  3. Add New Component                               |" << endl;
        cout << "|  4. Update Component                                |" << endl;
        cout << "|  5. Delete Component                                |" << endl;
        cout << "|  6. Search Component                                |" << endl;
        cout << "|  7. Save and Exit                                   |" << endl;
        cout << "|                                                       |" << endl;
        cout << "+-------------------------------------------------------+" << endl;
        cout << "| Enter your choice (1-7): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                db.displayAll();
                break;
            case 2:
                db.displayByRowAndColumn();
                break;
            case 3:
                db.addComponent();
                break;
            case 4:
                db.updateComponent();
                break;
            case 5:
                db.deleteComponent();
                break;
            case 6:
                db.searchComponent();
                break;
            case 7:
                cout << "\n| Saving data and exiting..." << endl;
                cout << string(80, '=') << endl;
                break;
            default:
                cout << "\n| [ERROR] Invalid choice! Please try again." << endl;
                cout << string(80, '=') << endl;
                pressAnyKey();
        }
    } while (choice != 7);
    
    clearScreen();
    cout << "\n" << string(80, '=') << endl;
    cout << "|" << setw(78) << right << "THANK YOU FOR USING COMLAB 1 INVENTORY SYSTEM" << " |" << endl;
    cout << string(80, '=') << endl;
    cout << "| Your data is saved in: comlab1_database.txt" << endl;
    cout << "| You can open this file in Notepad to view/modify the raw data." << endl;
    cout << string(80, '=') << endl;
    cout << "\n";
    
    return 0;
}S
