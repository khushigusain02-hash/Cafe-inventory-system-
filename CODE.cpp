#include <iostream>
#include <fstream>
using namespace std;

class Item
{
private:
    int itemID;
    string itemName;
    int quantity;

public:
    void addItem();
    void viewItems();
    void searchItem();
    void updateItem();
    void deleteItem();
};

// Add Item
void Item::addItem()
{
    ofstream file("inventory.txt", ios::app);

    cout << "Enter Item ID: ";
    cin >> itemID;
    cout << "Enter Item Name: ";
    cin >> itemName;
    cout << "Enter Quantity: ";
    cin >> quantity;

    file << itemID << " " << itemName << " " << quantity << endl;
    file.close();

    cout << "Item Added Successfully!\n";
}

// View Items
void Item::viewItems()
{
    ifstream file("inventory.txt");

    cout << "\nID\tName\tQuantity\n";
    while (file >> itemID >> itemName >> quantity)
    {
        cout << itemID << "\t" << itemName << "\t" << quantity << endl;
    }

    file.close();
}

// Search Item
void Item::searchItem()
{
    int id;
    bool found = false;

    cout << "Enter Item ID to search: ";
    cin >> id;

    ifstream file("inventory.txt");

    while (file >> itemID >> itemName >> quantity)
    {
        if (itemID == id)
        {
            cout << "Item Found\n";
            cout << itemID << " " << itemName << " " << quantity << endl;
            found = true;
        }
    }

    if (!found)
        cout << "Item Not Found\n";

    file.close();
}

// Update Item
void Item::updateItem()
{
    int id;
    bool found = false;

    cout << "Enter Item ID to update: ";
    cin >> id;

    ifstream file("inventory.txt");
    ofstream temp("temp.txt");

    while (file >> itemID >> itemName >> quantity)
    {
        if (itemID == id)
        {
            cout << "Enter New Name: ";
            cin >> itemName;
            cout << "Enter New Quantity: ";
            cin >> quantity;
            found = true;
        }

        temp << itemID << " " << itemName << " " << quantity << endl;
    }

    file.close();
    temp.close();

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    if (found)
        cout << "Item Updated Successfully\n";
    else
        cout << "Item Not Found\n";
}

// Delete Item
void Item::deleteItem()
{
    int id;
    bool found = false;

    cout << "Enter Item ID to delete: ";
    cin >> id;

    ifstream file("inventory.txt");
    ofstream temp("temp.txt");

    while (file >> itemID >> itemName >> quantity)
    {
        if (itemID != id)
        {
            temp << itemID << " " << itemName << " " << quantity << endl;
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    if (found)
        cout << "Item Deleted Successfully\n";
    else
        cout << "Item Not Found\n";
}

int main()
{
    Item obj;
    int choice;

    do
    {
        cout << "\n--- Cafe Inventory System ---\n";
        cout << "1. Add Item\n";
        cout << "2. Update Item\n";
        cout << "3. Delete Item\n";
        cout << "4. Search Item\n";
        cout << "5. View Items\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            obj.addItem();
            break;
        case 2:
            obj.updateItem();
            break;
        case 3:
            obj.deleteItem();
            break;
        case 4:
            obj.searchItem();
            break;
        case 5:
            obj.viewItems();
            break;
        case 6:
            cout << "Exiting Program...\n";
            break;
        default:
            cout << "Invalid Choice\n";
        }

    } while (choice != 6);

    return 0;
}
