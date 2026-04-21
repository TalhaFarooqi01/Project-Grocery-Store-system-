/*
    ============================================================
    |        SMART GROCERY STORE MANAGEMENT SYSTEM            |
    |----------------------------------------------------------|
    |  Developed For  : Programming Fundamentals Project       |
    |  Language       : C++                                    |
    |  Libraries Used : iostream, string                       |
    |  Concepts Used  : Variables, If/Else Conditions,         |
    |                   Loops, Arrays, Parallel Arrays,        |
    |                   Sorting (Bubble Sort)                  |
    |----------------------------------------------------------|
    |  Users          : 1) Admin   2) Customer                 |
    |  Features       : Full CRUD + History + Sorting          |
    ============================================================
*/

#include <iostream>
#include <string>
using namespace std;

// ============================================================
//                  GLOBAL CONSTANTS
//  These define the maximum capacity of all arrays
// ============================================================
const int MAX_PRODUCTS = 50;  // Max products the store can hold
const int MAX_CUSTOMERS = 20; // Max registered customers
const int MAX_HISTORY = 100;  // Max purchase history records
const int MAX_CART = 20;      // Max items in one shopping cart

// ============================================================
//         PARALLEL ARRAYS — PRODUCT INFORMATION
//  Each index (i) holds data for the same product across arrays
// ============================================================
string productName[MAX_PRODUCTS];     // Product names
string productCategory[MAX_PRODUCTS]; // Product categories
double productPrice[MAX_PRODUCTS];    // Prices in Rs
int productStock[MAX_PRODUCTS];       // Stock quantity
string productUnit[MAX_PRODUCTS];     // Unit: kg / ltr / pcs
int productCount = 0;                 // Total products currently stored

// ============================================================
//         PARALLEL ARRAYS — CUSTOMER INFORMATION
//  Each index (i) holds data for the same customer across arrays
// ============================================================
string customerName[MAX_CUSTOMERS];     // Full names
string customerUsername[MAX_CUSTOMERS]; // Login usernames
string customerPassword[MAX_CUSTOMERS]; // Login passwords
string customerPhone[MAX_CUSTOMERS];    // Contact numbers
double customerBalance[MAX_CUSTOMERS];  // Wallet balance in Rs
int customerCount = 0;                  // Total registered customers

// ============================================================
//         PARALLEL ARRAYS — PURCHASE HISTORY
//  Every checkout adds records here — maintained permanently
// ============================================================
string historyCustomer[MAX_HISTORY]; // Name of customer who bought
string historyProduct[MAX_HISTORY];  // Name of product purchased
int historyQty[MAX_HISTORY];         // Quantity purchased
double historyAmount[MAX_HISTORY];   // Total amount paid
int historyCount = 0;                // Total history records saved

// ============================================================
//         PARALLEL ARRAYS — SHOPPING CART (Temporary)
//  Cleared after each successful checkout
// ============================================================
string cartProduct[MAX_CART];  // Product name in cart
int cartQty[MAX_CART];         // Quantity of each item
double cartPrice[MAX_CART];    // Price per unit
double cartSubtotal[MAX_CART]; // Qty x Price for each item
int cartCount = 0;             // Total items currently in cart

// ============================================================
//         ADMIN CREDENTIALS — Fixed login details
// ============================================================
string adminUsername = "admin";
string adminPassword = "admin123";

// ============================================================
//            HELPER — Print decorative separator lines
// ============================================================
void printLine()
{
    cout << "------------------------------------------------------------" << endl;
}

void printDoubleLine()
{
    cout << "============================================================" << endl;
}

// ============================================================
//    LOAD DEFAULT PRODUCTS — Pre-fills store on startup
// ============================================================
void loadDefaultProducts()
{

    // Each product fills the same index across all parallel arrays
    productName[0] = "Basmati Rice";
    productCategory[0] = "Grains";
    productPrice[0] = 180.0;
    productStock[0] = 100;
    productUnit[0] = "kg";

    productName[1] = "Sugar";
    productCategory[1] = "Essentials";
    productPrice[1] = 90.0;
    productStock[1] = 80;
    productUnit[1] = "kg";

    productName[2] = "Cooking Oil";
    productCategory[2] = "Essentials";
    productPrice[2] = 300.0;
    productStock[2] = 50;
    productUnit[2] = "ltr";

    productName[3] = "Wheat Flour";
    productCategory[3] = "Grains";
    productPrice[3] = 70.0;
    productStock[3] = 120;
    productUnit[3] = "kg";

    productName[4] = "Milk";
    productCategory[4] = "Dairy";
    productPrice[4] = 120.0;
    productStock[4] = 60;
    productUnit[4] = "ltr";

    productName[5] = "Tea Bags";
    productCategory[5] = "Beverages";
    productPrice[5] = 250.0;
    productStock[5] = 40;
    productUnit[5] = "pcs";

    productName[6] = "Salt";
    productCategory[6] = "Essentials";
    productPrice[6] = 30.0;
    productStock[6] = 200;
    productUnit[6] = "kg";

    productName[7] = "Eggs";
    productCategory[7] = "Dairy";
    productPrice[7] = 15.0;
    productStock[7] = 150;
    productUnit[7] = "pcs";

    productCount = 8; // 8 products pre-loaded
}

// ============================================================
//    LOAD DEFAULT CUSTOMERS — Pre-fills customers on startup
// ============================================================
void loadDefaultCustomers()
{

    customerName[0] = "Ali Hassan";
    customerUsername[0] = "ali";
    customerPassword[0] = "ali123";
    customerPhone[0] = "0300-1234567";
    customerBalance[0] = 2000.0;

    customerName[1] = "Sara Khan";
    customerUsername[1] = "sara";
    customerPassword[1] = "sara123";
    customerPhone[1] = "0311-9876543";
    customerBalance[1] = 3500.0;

    customerCount = 2;
}

// ============================================================
//         HELPER — Display one product row neatly
// ============================================================
void displayProductRow(int i)
{
    // Prints a single product row with proper spacing
    cout << "  " << i + 1 << " | " << productName[i];
    for (int s = productName[i].length(); s < 17; s++)
        cout << " ";
    cout << "| " << productCategory[i];
    for (int s = productCategory[i].length(); s < 11; s++)
        cout << " ";
    cout << "| Rs " << productPrice[i];
    if (productPrice[i] < 100)
        cout << "     ";
    else if (productPrice[i] < 1000)
        cout << "    ";
    else
        cout << "   ";
    cout << "| " << productStock[i] << "     | " << productUnit[i] << endl;
}

// ============================================================
// ==================  SORTING FUNCTIONS  =====================
//
//  Algorithm Used: BUBBLE SORT
//  Bubble Sort compares adjacent elements and swaps them
//  if they are in the wrong order — repeated until sorted.
//
//  IMPORTANT: Since we use PARALLEL ARRAYS, whenever we swap
//  one array we MUST swap ALL parallel arrays together so data
//  stays aligned (same index = same product).
// ============================================================

// ---- Swap all product parallel arrays at index i and j ----
void swapProducts(int i, int j)
{
    // Swap names
    string tempStr = productName[i];
    productName[i] = productName[j];
    productName[j] = tempStr;

    // Swap categories
    tempStr = productCategory[i];
    productCategory[i] = productCategory[j];
    productCategory[j] = tempStr;

    // Swap prices
    double tempDouble = productPrice[i];
    productPrice[i] = productPrice[j];
    productPrice[j] = tempDouble;

    // Swap stock quantities
    int tempInt = productStock[i];
    productStock[i] = productStock[j];
    productStock[j] = tempInt;

    // Swap units
    tempStr = productUnit[i];
    productUnit[i] = productUnit[j];
    productUnit[j] = tempStr;
}

// ---- SORT PRODUCTS BY PRICE: Low to High (Ascending) ----
void sortProductsByPriceLowHigh()
{
    // Bubble sort: compare adjacent prices, swap if left > right
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productPrice[j] > productPrice[j + 1])
            {
                swapProducts(j, j + 1); // Swap all parallel arrays together
            }
        }
    }
    cout << "\n[+] Products sorted by Price: Low to High" << endl;
}

// ---- SORT PRODUCTS BY PRICE: High to Low (Descending) ----
void sortProductsByPriceHighLow()
{
    // Bubble sort: swap if left price < right price
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productPrice[j] < productPrice[j + 1])
            {
                swapProducts(j, j + 1);
            }
        }
    }
    cout << "\n[+] Products sorted by Price: High to Low" << endl;
}

// ---- SORT PRODUCTS BY STOCK: Low to High (Least Stock First) ----
void sortProductsByStockLowHigh()
{
    // Bubble sort on stock values in ascending order
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productStock[j] > productStock[j + 1])
            {
                swapProducts(j, j + 1);
            }
        }
    }
    cout << "\n[+] Products sorted by Stock: Low to High" << endl;
}

// ---- SORT PRODUCTS BY STOCK: High to Low (Most Stock First) ----
void sortProductsByStockHighLow()
{
    // Bubble sort on stock values in descending order
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productStock[j] < productStock[j + 1])
            {
                swapProducts(j, j + 1);
            }
        }
    }
    cout << "\n[+] Products sorted by Stock: High to Low" << endl;
}

// ---- SORT PRODUCTS BY NAME: A to Z (Alphabetical) ----
void sortProductsByNameAZ()
{
    // Bubble sort using string comparison (< for alphabetical order)
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productName[j] > productName[j + 1])
            {
                swapProducts(j, j + 1);
            }
        }
    }
    cout << "\n[+] Products sorted by Name: A to Z" << endl;
}

// ---- SORT PRODUCTS BY CATEGORY: A to Z ----
void sortProductsByCategory()
{
    // Bubble sort using category string comparison
    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            if (productCategory[j] > productCategory[j + 1])
            {
                swapProducts(j, j + 1);
            }
        }
    }
    cout << "\n[+] Products sorted by Category: A to Z" << endl;
}

// ---- Swap history parallel arrays at index i and j ----
void swapHistory(int i, int j)
{
    string tempStr = historyCustomer[i];
    historyCustomer[i] = historyCustomer[j];
    historyCustomer[j] = tempStr;

    tempStr = historyProduct[i];
    historyProduct[i] = historyProduct[j];
    historyProduct[j] = tempStr;

    int tempInt = historyQty[i];
    historyQty[i] = historyQty[j];
    historyQty[j] = tempInt;

    double tempDbl = historyAmount[i];
    historyAmount[i] = historyAmount[j];
    historyAmount[j] = tempDbl;
}

// ---- SORT HISTORY BY AMOUNT: Low to High ----
void sortHistoryByAmountLowHigh()
{
    for (int i = 0; i < historyCount - 1; i++)
    {
        for (int j = 0; j < historyCount - i - 1; j++)
        {
            if (historyAmount[j] > historyAmount[j + 1])
            {
                swapHistory(j, j + 1);
            }
        }
    }
    cout << "\n[+] History sorted by Amount: Low to High" << endl;
}

// ---- SORT HISTORY BY AMOUNT: High to Low ----
void sortHistoryByAmountHighLow()
{
    for (int i = 0; i < historyCount - 1; i++)
    {
        for (int j = 0; j < historyCount - i - 1; j++)
        {
            if (historyAmount[j] < historyAmount[j + 1])
            {
                swapHistory(j, j + 1);
            }
        }
    }
    cout << "\n[+] History sorted by Amount: High to Low" << endl;
}

// ---- SORT CUSTOMERS BY BALANCE: High to Low ----
void swapCustomers(int i, int j)
{
    string tempStr = customerName[i];
    customerName[i] = customerName[j];
    customerName[j] = tempStr;

    tempStr = customerUsername[i];
    customerUsername[i] = customerUsername[j];
    customerUsername[j] = tempStr;

    tempStr = customerPassword[i];
    customerPassword[i] = customerPassword[j];
    customerPassword[j] = tempStr;

    tempStr = customerPhone[i];
    customerPhone[i] = customerPhone[j];
    customerPhone[j] = tempStr;

    double tempDbl = customerBalance[i];
    customerBalance[i] = customerBalance[j];
    customerBalance[j] = tempDbl;
}

void sortCustomersByBalanceHighLow()
{
    for (int i = 0; i < customerCount - 1; i++)
    {
        for (int j = 0; j < customerCount - i - 1; j++)
        {
            if (customerBalance[j] < customerBalance[j + 1])
            {
                swapCustomers(j, j + 1);
            }
        }
    }
    cout << "\n[+] Customers sorted by Balance: High to Low" << endl;
}

// ============================================================
//    SORTING MENU — Admin: Sort Products Sub-Menu
// ============================================================
void adminSortProductsMenu()
{
    if (productCount == 0)
    {
        cout << "\n[!] No products to sort!" << endl;
        return;
    }

    int sc;
    cout << "\n===== SORT PRODUCTS =====" << endl;
    cout << "  Press 1 : Price  — Low to High" << endl;
    cout << "  Press 2 : Price  — High to Low" << endl;
    cout << "  Press 3 : Stock  — Low to High" << endl;
    cout << "  Press 4 : Stock  — High to Low" << endl;
    cout << "  Press 5 : Name   — A to Z" << endl;
    cout << "  Press 6 : Category — A to Z" << endl;
    cout << "Enter sort choice: ";
    cin >> sc;

    // Apply the chosen sort and then display the result
    if (sc == 1)
        sortProductsByPriceLowHigh();
    else if (sc == 2)
        sortProductsByPriceHighLow();
    else if (sc == 3)
        sortProductsByStockLowHigh();
    else if (sc == 4)
        sortProductsByStockHighLow();
    else if (sc == 5)
        sortProductsByNameAZ();
    else if (sc == 6)
        sortProductsByCategory();
    else
    {
        cout << "[!] Invalid sort choice!" << endl;
        return;
    }

    // Show the sorted result immediately
    cout << "\n===== SORTED PRODUCTS =====" << endl;
    cout << " NO | NAME             | CATEGORY   | PRICE     | STOCK | UNIT" << endl;
    printLine();
    for (int i = 0; i < productCount; i++)
    {
        displayProductRow(i);
    }
    printLine();
}

// ============================================================
//    SORTING MENU — Admin: Sort History Sub-Menu
// ============================================================
void adminSortHistoryMenu()
{
    if (historyCount == 0)
    {
        cout << "\n[!] No history to sort!" << endl;
        return;
    }

    int sc;
    cout << "\n===== SORT PURCHASE HISTORY =====" << endl;
    cout << "  Press 1 : Amount — Low to High" << endl;
    cout << "  Press 2 : Amount — High to Low" << endl;
    cout << "Enter sort choice: ";
    cin >> sc;

    if (sc == 1)
        sortHistoryByAmountLowHigh();
    else if (sc == 2)
        sortHistoryByAmountHighLow();
    else
    {
        cout << "[!] Invalid sort choice!" << endl;
        return;
    }

    // Display sorted history
    cout << "\n===== SORTED PURCHASE HISTORY =====" << endl;
    cout << " NO | CUSTOMER       | PRODUCT       | QTY | AMOUNT" << endl;
    printLine();
    for (int i = 0; i < historyCount; i++)
    {
        cout << "  " << i + 1 << " | " << historyCustomer[i];
        for (int s = historyCustomer[i].length(); s < 15; s++)
            cout << " ";
        cout << "| " << historyProduct[i];
        for (int s = historyProduct[i].length(); s < 14; s++)
            cout << " ";
        cout << "| " << historyQty[i] << "   | Rs " << historyAmount[i] << endl;
    }
    printLine();
}

// ============================================================
//    SORTING MENU — Customer: Sort Products Sub-Menu
// ============================================================
void customerSortProductsMenu()
{
    if (productCount == 0)
    {
        cout << "\n[!] No products available!" << endl;
        return;
    }

    int sc;
    cout << "\n===== SORT PRODUCTS =====" << endl;
    cout << "  Press 1 : Price — Low to High (Cheapest First)" << endl;
    cout << "  Press 2 : Price — High to Low (Expensive First)" << endl;
    cout << "  Press 3 : Stock — Low to High" << endl;
    cout << "  Press 4 : Stock — High to Low" << endl;
    cout << "  Press 5 : Name  — A to Z" << endl;
    cout << "  Press 6 : Category — A to Z" << endl;
    cout << "Enter sort choice: ";
    cin >> sc;

    if (sc == 1)
        sortProductsByPriceLowHigh();
    else if (sc == 2)
        sortProductsByPriceHighLow();
    else if (sc == 3)
        sortProductsByStockLowHigh();
    else if (sc == 4)
        sortProductsByStockHighLow();
    else if (sc == 5)
        sortProductsByNameAZ();
    else if (sc == 6)
        sortProductsByCategory();
    else
    {
        cout << "[!] Invalid sort choice!" << endl;
        return;
    }

    // Show sorted result to customer (only in-stock items)
    cout << "\n===== SORTED PRODUCTS =====" << endl;
    cout << " NO | PRODUCT           | CATEGORY   | PRICE     | STOCK" << endl;
    printLine();
    for (int i = 0; i < productCount; i++)
    {
        if (productStock[i] > 0)
        {
            cout << "  " << i + 1 << " | " << productName[i];
            for (int s = productName[i].length(); s < 18; s++)
                cout << " ";
            cout << "| " << productCategory[i];
            for (int s = productCategory[i].length(); s < 11; s++)
                cout << " ";
            cout << "| Rs " << productPrice[i];
            if (productPrice[i] < 100)
                cout << "     ";
            else if (productPrice[i] < 1000)
                cout << "    ";
            else
                cout << "   ";
            cout << "| " << productStock[i] << " " << productUnit[i] << endl;
        }
    }
    printLine();
}

// ============================================================
// ==================  ADMIN FUNCTIONS  =======================
// ============================================================

// ---- ADMIN: Add New Product (CREATE) ----
void adminAddProduct()
{
    if (productCount >= MAX_PRODUCTS)
    {
        cout << "\n[!] Product list is full!" << endl;
        return;
    }

    cout << "\n========== ADD NEW PRODUCT ==========" << endl;

    // Each field fills the same index across all parallel arrays
    cout << "Enter Product Name     : ";
    cin.ignore();
    getline(cin, productName[productCount]);

    cout << "Enter Category         : ";
    getline(cin, productCategory[productCount]);

    cout << "Enter Price (Rs)       : ";
    cin >> productPrice[productCount];

    cout << "Enter Stock Quantity   : ";
    cin >> productStock[productCount];

    cout << "Enter Unit (kg/ltr/pcs): ";
    cin >> productUnit[productCount];

    productCount++; // Move to next available index
    cout << "\n[+] Product added! Total Products: " << productCount << endl;
}

// ---- ADMIN: View All Products (READ) ----
void adminViewProducts()
{
    cout << "\n==================== ALL PRODUCTS ====================" << endl;
    cout << " NO | NAME             | CATEGORY   | PRICE     | STOCK | UNIT" << endl;
    printLine();

    if (productCount == 0)
    {
        cout << "  No products found!" << endl;
    }
    else
    {
        // Loop through all products and display each row
        for (int i = 0; i < productCount; i++)
        {
            displayProductRow(i);
        }
    }
    printLine();
}

// ---- ADMIN: Update Product (UPDATE) ----
void adminUpdateProduct()
{
    adminViewProducts();

    if (productCount == 0)
        return;

    int pno;
    cout << "\nEnter product number to update: ";
    cin >> pno;

    if (pno < 1 || pno > productCount)
    {
        cout << "[!] Invalid product number!" << endl;
        return;
    }

    int idx = pno - 1; // Convert to 0-based array index

    cout << "\n--- Updating: " << productName[idx] << " ---" << endl;
    cout << "  1. Name" << endl;
    cout << "  2. Category" << endl;
    cout << "  3. Price" << endl;
    cout << "  4. Stock" << endl;
    cout << "  5. Unit" << endl;
    cout << "Enter choice: ";

    int uch;
    cin >> uch;

    // Update only the selected field in the corresponding array
    if (uch == 1)
    {
        cout << "Enter new name: ";
        cin.ignore();
        getline(cin, productName[idx]);
        cout << "[+] Name updated!" << endl;
    }
    else if (uch == 2)
    {
        cout << "Enter new category: ";
        cin.ignore();
        getline(cin, productCategory[idx]);
        cout << "[+] Category updated!" << endl;
    }
    else if (uch == 3)
    {
        cout << "Enter new price: Rs ";
        cin >> productPrice[idx];
        cout << "[+] Price updated!" << endl;
    }
    else if (uch == 4)
    {
        cout << "Enter new stock: ";
        cin >> productStock[idx];
        cout << "[+] Stock updated!" << endl;
    }
    else if (uch == 5)
    {
        cout << "Enter new unit: ";
        cin >> productUnit[idx];
        cout << "[+] Unit updated!" << endl;
    }
    else
    {
        cout << "[!] Invalid choice!" << endl;
    }
}

// ---- ADMIN: Delete Product (DELETE) ----
void adminDeleteProduct()
{
    adminViewProducts();

    if (productCount == 0)
        return;

    int pno;
    cout << "\nEnter product number to DELETE: ";
    cin >> pno;

    if (pno < 1 || pno > productCount)
    {
        cout << "[!] Invalid product number!" << endl;
        return;
    }

    int idx = pno - 1;
    string deletedName = productName[idx];

    // Shift ALL parallel arrays one position left to fill the gap
    for (int i = idx; i < productCount - 1; i++)
    {
        productName[i] = productName[i + 1];
        productCategory[i] = productCategory[i + 1];
        productPrice[i] = productPrice[i + 1];
        productStock[i] = productStock[i + 1];
        productUnit[i] = productUnit[i + 1];
    }

    productCount--;
    cout << "\n[-] Product '" << deletedName << "' deleted!" << endl;
}

// ---- ADMIN: View All Customers (READ) ----
void adminViewCustomers()
{
    cout << "\n========== ALL REGISTERED CUSTOMERS ==========" << endl;
    cout << " NO | NAME           | USERNAME | PHONE        | BALANCE" << endl;
    printLine();

    if (customerCount == 0)
    {
        cout << "  No customers registered yet!" << endl;
    }
    else
    {
        for (int i = 0; i < customerCount; i++)
        {
            cout << "  " << i + 1 << " | " << customerName[i];
            for (int s = customerName[i].length(); s < 15; s++)
                cout << " ";
            cout << "| " << customerUsername[i];
            for (int s = customerUsername[i].length(); s < 9; s++)
                cout << " ";
            cout << "| " << customerPhone[i] << " | Rs " << customerBalance[i] << endl;
        }
    }
    printLine();
}

// ---- ADMIN: Update Customer Balance ----
void adminUpdateCustomerBalance()
{
    adminViewCustomers();

    if (customerCount == 0)
        return;

    int cno;
    cout << "\nEnter customer number to update balance: ";
    cin >> cno;

    if (cno < 1 || cno > customerCount)
    {
        cout << "[!] Invalid number!" << endl;
        return;
    }

    int idx = cno - 1;
    cout << "Current Balance: Rs " << customerBalance[idx] << endl;
    cout << "Enter new balance: Rs ";
    cin >> customerBalance[idx];
    cout << "[+] Balance updated to Rs " << customerBalance[idx] << endl;
}

// ---- ADMIN: Delete Customer (DELETE) ----
void adminDeleteCustomer()
{
    adminViewCustomers();

    if (customerCount == 0)
        return;

    int cno;
    cout << "\nEnter customer number to DELETE: ";
    cin >> cno;

    if (cno < 1 || cno > customerCount)
    {
        cout << "[!] Invalid customer number!" << endl;
        return;
    }

    int idx = cno - 1;
    string deletedName = customerName[idx];

    // Shift all customer parallel arrays left to remove the entry
    for (int i = idx; i < customerCount - 1; i++)
    {
        customerName[i] = customerName[i + 1];
        customerUsername[i] = customerUsername[i + 1];
        customerPassword[i] = customerPassword[i + 1];
        customerPhone[i] = customerPhone[i + 1];
        customerBalance[i] = customerBalance[i + 1];
    }

    customerCount--;
    cout << "\n[-] Customer '" << deletedName << "' removed!" << endl;
}

// ---- ADMIN: View Full Purchase History (READ) ----
void adminViewHistory()
{
    cout << "\n========== FULL PURCHASE HISTORY ==========" << endl;
    cout << " NO | CUSTOMER       | PRODUCT       | QTY | AMOUNT" << endl;
    printLine();

    if (historyCount == 0)
    {
        cout << "  No purchase history yet!" << endl;
    }
    else
    {
        for (int i = 0; i < historyCount; i++)
        {
            cout << "  " << i + 1 << " | " << historyCustomer[i];
            for (int s = historyCustomer[i].length(); s < 15; s++)
                cout << " ";
            cout << "| " << historyProduct[i];
            for (int s = historyProduct[i].length(); s < 14; s++)
                cout << " ";
            cout << "| " << historyQty[i] << "   | Rs " << historyAmount[i] << endl;
        }
    }
    printLine();
    cout << "  Total Records: " << historyCount << endl;
}

// ---- ADMIN: Low Stock Alert ----
void adminLowStockAlert()
{
    int threshold;
    cout << "\nEnter stock threshold to flag (e.g. 10): ";
    cin >> threshold;

    cout << "\n====== LOW STOCK ALERT (Below " << threshold << " units) ======" << endl;
    bool found = false;

    // Loop through all products to find those below threshold
    for (int i = 0; i < productCount; i++)
    {
        if (productStock[i] <= threshold)
        {
            cout << "  [!] " << productName[i]
                 << " — Stock: " << productStock[i]
                 << " " << productUnit[i] << endl;
            found = true;
        }
    }

    if (!found)
        cout << "  All products have sufficient stock!" << endl;
}

// ---- ADMIN: Sales Summary Report ----
void adminSalesSummary()
{
    double totalSales = 0;

    // Sum all purchase amounts from history array
    for (int i = 0; i < historyCount; i++)
    {
        totalSales += historyAmount[i];
    }

    cout << "\n========== SALES SUMMARY ==========" << endl;
    cout << "  Total Transactions : " << historyCount << endl;
    cout << "  Total Revenue      : Rs " << totalSales << endl;
    cout << "  Total Products     : " << productCount << endl;
    cout << "  Total Customers    : " << customerCount << endl;
    printLine();
}

// ---- ADMIN: Sort Customers by Balance (Richest First) ----
void adminViewCustomersSorted()
{
    sortCustomersByBalanceHighLow(); // Sort first
    cout << "\n===== CUSTOMERS — Sorted by Balance (High to Low) =====" << endl;
    adminViewCustomers(); // Then display
}

// ============================================================
// ================  CUSTOMER FUNCTIONS  ======================
// ============================================================

// ---- CUSTOMER: Register New Account (CREATE) ----
void customerRegister()
{
    if (customerCount >= MAX_CUSTOMERS)
    {
        cout << "\n[!] Registration full!" << endl;
        return;
    }

    cout << "\n========== CUSTOMER REGISTRATION ==========" << endl;

    cout << "Enter Full Name     : ";
    cin.ignore();
    getline(cin, customerName[customerCount]);

    cout << "Enter Username      : ";
    cin >> customerUsername[customerCount];

    cout << "Enter Password      : ";
    cin >> customerPassword[customerCount];

    cout << "Enter Phone Number  : ";
    cin >> customerPhone[customerCount];

    customerBalance[customerCount] = 0.0; // New accounts start with Rs 0

    customerCount++;
    cout << "\n[+] Registration successful! You can now login." << endl;
}

// ---- CUSTOMER: Login — Returns customer index or -1 ----
int customerLogin()
{
    string uname, pass;
    cout << "\n========== CUSTOMER LOGIN ==========" << endl;
    cout << "Enter Username: ";
    cin >> uname;
    cout << "Enter Password: ";
    cin >> pass;

    // Search all customers for a matching username + password
    for (int i = 0; i < customerCount; i++)
    {
        if (customerUsername[i] == uname && customerPassword[i] == pass)
        {
            cout << "\n[+] Welcome, " << customerName[i] << "!" << endl;
            return i; // Return the customer's index
        }
    }

    cout << "\n[!] Invalid username or password!" << endl;
    return -1; // Login failed
}

// ---- CUSTOMER: View Profile (READ) ----
void customerViewProfile(int idx)
{
    cout << "\n========== MY PROFILE ==========" << endl;
    cout << "  Name     : " << customerName[idx] << endl;
    cout << "  Username : " << customerUsername[idx] << endl;
    cout << "  Phone    : " << customerPhone[idx] << endl;
    cout << "  Balance  : Rs " << customerBalance[idx] << endl;
    printLine();
}

// ---- CUSTOMER: Update Profile (UPDATE) ----
void customerUpdateProfile(int idx)
{
    cout << "\n========== UPDATE PROFILE ==========" << endl;
    cout << "  1. Update Name" << endl;
    cout << "  2. Update Phone" << endl;
    cout << "  3. Update Password" << endl;
    cout << "Enter choice: ";

    int ch;
    cin >> ch;

    if (ch == 1)
    {
        cout << "Enter new name: ";
        cin.ignore();
        getline(cin, customerName[idx]);
        cout << "[+] Name updated!" << endl;
    }
    else if (ch == 2)
    {
        cout << "Enter new phone: ";
        cin >> customerPhone[idx];
        cout << "[+] Phone updated!" << endl;
    }
    else if (ch == 3)
    {
        string oldPass;
        cout << "Enter current password: ";
        cin >> oldPass;
        // Verify old password before allowing the update
        if (oldPass == customerPassword[idx])
        {
            cout << "Enter new password: ";
            cin >> customerPassword[idx];
            cout << "[+] Password updated!" << endl;
        }
        else
        {
            cout << "[!] Incorrect current password!" << endl;
        }
    }
    else
    {
        cout << "[!] Invalid choice!" << endl;
    }
}

// ---- CUSTOMER: Add Money to Wallet ----
void customerAddBalance(int idx)
{
    double amount;
    cout << "\nCurrent Balance: Rs " << customerBalance[idx] << endl;
    cout << "Enter amount to add: Rs ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "[!] Amount must be greater than zero!" << endl;
    }
    else
    {
        customerBalance[idx] += amount;
        cout << "[+] Rs " << amount << " added! New Balance: Rs " << customerBalance[idx] << endl;
    }
}

// ---- CUSTOMER: Browse All In-Stock Products (READ) ----
void customerBrowseProducts()
{
    cout << "\n================ AVAILABLE PRODUCTS ================" << endl;
    cout << " NO | PRODUCT           | CATEGORY   | PRICE     | STOCK" << endl;
    printLine();

    if (productCount == 0)
    {
        cout << "  No products available!" << endl;
    }
    else
    {
        for (int i = 0; i < productCount; i++)
        {
            if (productStock[i] > 0)
            { // Only show in-stock items
                cout << "  " << i + 1 << " | " << productName[i];
                for (int s = productName[i].length(); s < 18; s++)
                    cout << " ";
                cout << "| " << productCategory[i];
                for (int s = productCategory[i].length(); s < 11; s++)
                    cout << " ";
                cout << "| Rs " << productPrice[i];
                if (productPrice[i] < 100)
                    cout << "     ";
                else if (productPrice[i] < 1000)
                    cout << "    ";
                else
                    cout << "   ";
                cout << "| " << productStock[i] << " " << productUnit[i] << endl;
            }
        }
    }
    printLine();
}

// ---- CUSTOMER: Add Item to Cart ----
void customerAddToCart()
{
    customerBrowseProducts();

    if (productCount == 0)
        return;

    int pno, qty;
    cout << "\nEnter product number to add to cart: ";
    cin >> pno;

    if (pno < 1 || pno > productCount)
    {
        cout << "[!] Invalid product number!" << endl;
        return;
    }

    int idx = pno - 1;

    if (productStock[idx] <= 0)
    {
        cout << "[!] This product is out of stock!" << endl;
        return;
    }

    cout << "Enter quantity: ";
    cin >> qty;

    if (qty <= 0)
    {
        cout << "[!] Quantity must be greater than 0!" << endl;
    }
    else if (qty > productStock[idx])
    {
        cout << "[!] Only " << productStock[idx] << " " << productUnit[idx] << " available!" << endl;
    }
    else if (cartCount >= MAX_CART)
    {
        cout << "[!] Cart is full! Checkout first." << endl;
    }
    else
    {
        // Check if this product already exists in the cart
        bool found = false;
        for (int i = 0; i < cartCount; i++)
        {
            if (cartProduct[i] == productName[idx])
            {
                cartQty[i] += qty;
                cartSubtotal[i] = cartQty[i] * cartPrice[i];
                found = true;
                cout << "[+] Quantity updated in cart!" << endl;
                break;
            }
        }

        if (!found)
        {
            // Add as a new entry in cart parallel arrays
            cartProduct[cartCount] = productName[idx];
            cartQty[cartCount] = qty;
            cartPrice[cartCount] = productPrice[idx];
            cartSubtotal[cartCount] = qty * productPrice[idx];
            cartCount++;
            cout << "[+] " << productName[idx] << " x" << qty << " added to cart!" << endl;
        }
    }
}

// ---- CUSTOMER: View Cart ----
void customerViewCart()
{
    cout << "\n========== YOUR SHOPPING CART ==========" << endl;

    if (cartCount == 0)
    {
        cout << "  Your cart is empty!" << endl;
        return;
    }

    double grandTotal = 0;
    cout << " NO | PRODUCT           | QTY | PRICE     | SUBTOTAL" << endl;
    printLine();

    for (int i = 0; i < cartCount; i++)
    {
        cout << "  " << i + 1 << " | " << cartProduct[i];
        for (int s = cartProduct[i].length(); s < 18; s++)
            cout << " ";
        cout << "| " << cartQty[i] << "   | Rs " << cartPrice[i];
        if (cartPrice[i] < 100)
            cout << "     ";
        else if (cartPrice[i] < 1000)
            cout << "    ";
        else
            cout << "   ";
        cout << "| Rs " << cartSubtotal[i] << endl;
        grandTotal += cartSubtotal[i];
    }

    printLine();
    cout << "  TOTAL AMOUNT: Rs " << grandTotal << endl;
    printLine();
}

// ---- CUSTOMER: Remove Item from Cart (DELETE) ----
void customerRemoveFromCart()
{
    customerViewCart();

    if (cartCount == 0)
        return;

    int cno;
    cout << "\nEnter cart item number to remove: ";
    cin >> cno;

    if (cno < 1 || cno > cartCount)
    {
        cout << "[!] Invalid cart item number!" << endl;
        return;
    }

    int idx = cno - 1;
    string removedItem = cartProduct[idx];

    // Shift cart parallel arrays left to remove the item
    for (int i = idx; i < cartCount - 1; i++)
    {
        cartProduct[i] = cartProduct[i + 1];
        cartQty[i] = cartQty[i + 1];
        cartPrice[i] = cartPrice[i + 1];
        cartSubtotal[i] = cartSubtotal[i + 1];
    }

    cartCount--;
    cout << "[-] '" << removedItem << "' removed from cart!" << endl;
}

// ---- CUSTOMER: Checkout & Pay ----
void customerCheckout(int custIdx)
{
    customerViewCart();

    if (cartCount == 0)
        return;

    // Calculate grand total from all cart subtotals
    double grandTotal = 0;
    for (int i = 0; i < cartCount; i++)
    {
        grandTotal += cartSubtotal[i];
    }

    cout << "\n  Wallet Balance : Rs " << customerBalance[custIdx] << endl;
    cout << "  Total Bill     : Rs " << grandTotal << endl;

    if (customerBalance[custIdx] < grandTotal)
    {
        cout << "\n[!] Insufficient balance! Add money to your wallet first." << endl;
        return;
    }

    char confirm;
    cout << "\nConfirm purchase? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
    {

        customerBalance[custIdx] -= grandTotal; // Deduct from wallet

        printDoubleLine();
        cout << "||              PURCHASE RECEIPT                          ||" << endl;
        cout << "||          SMART GROCERY STORE                           ||" << endl;
        printDoubleLine();
        cout << "  Customer : " << customerName[custIdx] << endl;
        printLine();

        for (int i = 0; i < cartCount; i++)
        {
            cout << "  " << cartProduct[i];
            for (int s = cartProduct[i].length(); s < 20; s++)
                cout << " ";
            cout << "x" << cartQty[i] << "   Rs " << cartSubtotal[i] << endl;

            // Deduct purchased quantity from product stock
            for (int j = 0; j < productCount; j++)
            {
                if (productName[j] == cartProduct[i])
                {
                    productStock[j] -= cartQty[i];
                    break;
                }
            }

            // Save this purchase to history parallel arrays
            if (historyCount < MAX_HISTORY)
            {
                historyCustomer[historyCount] = customerName[custIdx];
                historyProduct[historyCount] = cartProduct[i];
                historyQty[historyCount] = cartQty[i];
                historyAmount[historyCount] = cartSubtotal[i];
                historyCount++;
            }
        }

        printLine();
        cout << "  TOTAL PAID    : Rs " << grandTotal << endl;
        cout << "  REMAINING BAL : Rs " << customerBalance[custIdx] << endl;
        printDoubleLine();
        cout << "  Thank you for shopping! Visit again :)" << endl;
        printDoubleLine();

        cartCount = 0; // Clear cart after successful checkout
    }
    else
    {
        cout << "  Checkout cancelled." << endl;
    }
}

// ---- CUSTOMER: Search Product by Name ----
void customerSearchProduct()
{
    string keyword;
    cout << "\nEnter product name to search: ";
    cin.ignore();
    getline(cin, keyword);

    cout << "\n====== SEARCH RESULTS FOR: " << keyword << " ======" << endl;
    bool found = false;

    // Search all products for the keyword (partial match using find)
    for (int i = 0; i < productCount; i++)
    {
        // Convert both to lowercase for case-insensitive comparison
        string pname = productName[i];
        string kw = keyword;
        for (int c = 0; c < (int)pname.length(); c++)
            if (pname[c] >= 'A' && pname[c] <= 'Z')
                pname[c] += 32;
        for (int c = 0; c < (int)kw.length(); c++)
            if (kw[c] >= 'A' && kw[c] <= 'Z')
                kw[c] += 32;

        if (pname.find(kw) != string::npos)
        {
            cout << "  [" << i + 1 << "] " << productName[i]
                 << " | Rs " << productPrice[i]
                 << " | Stock: " << productStock[i]
                 << " " << productUnit[i] << endl;
            found = true;
        }
    }

    if (!found)
        cout << "  No products found matching '" << keyword << "'!" << endl;
}

// ---- CUSTOMER: View My Purchase History ----
void customerViewHistory(int custIdx)
{
    cout << "\n========== MY PURCHASE HISTORY ==========" << endl;
    cout << " NO | PRODUCT           | QTY | AMOUNT" << endl;
    printLine();

    int myCount = 0;
    double myTotal = 0;

    // Filter history array to show only this customer's transactions
    for (int i = 0; i < historyCount; i++)
    {
        if (historyCustomer[i] == customerName[custIdx])
        {
            myCount++;
            cout << "  " << myCount << " | " << historyProduct[i];
            for (int s = historyProduct[i].length(); s < 18; s++)
                cout << " ";
            cout << "| " << historyQty[i] << "   | Rs " << historyAmount[i] << endl;
            myTotal += historyAmount[i];
        }
    }

    if (myCount == 0)
    {
        cout << "  No purchase history found!" << endl;
    }
    else
    {
        printLine();
        cout << "  Total Spent: Rs " << myTotal
             << " in " << myCount << " transactions." << endl;
    }
    printLine();
}

// ============================================================
//                    ADMIN MENU LOOP
// ============================================================
void adminMenu()
{
    string uname, pass;
    cout << "\n========== ADMIN LOGIN ==========" << endl;
    cout << "Enter Username: ";
    cin >> uname;
    cout << "Enter Password: ";
    cin >> pass;

    // Check credentials against fixed admin values
    if (uname != adminUsername || pass != adminPassword)
    {
        cout << "\n[!] Invalid admin credentials!" << endl;
        return;
    }

    cout << "\n[+] Admin login successful!" << endl;

    int choice;

    do
    {
        cout << "\n============================================" << endl;
        cout << "         ADMIN CONTROL PANEL               " << endl;
        cout << "============================================" << endl;
        cout << "  --- PRODUCT MANAGEMENT ---" << endl;
        cout << "  Press 1  : Add New Product" << endl;
        cout << "  Press 2  : View All Products" << endl;
        cout << "  Press 3  : Update Product" << endl;
        cout << "  Press 4  : Delete Product" << endl;
        cout << "  Press 5  : Low Stock Alert" << endl;
        cout << "  --- SORTING ---" << endl;
        cout << "  Press 6  : Sort & View Products" << endl;
        cout << "  Press 7  : Sort & View History" << endl;
        cout << "  Press 8  : View Customers by Balance" << endl;
        cout << "  --- CUSTOMER MANAGEMENT ---" << endl;
        cout << "  Press 9  : View All Customers" << endl;
        cout << "  Press 10 : Update Customer Balance" << endl;
        cout << "  Press 11 : Delete Customer Account" << endl;
        cout << "  --- REPORTS ---" << endl;
        cout << "  Press 12 : View Full Purchase History" << endl;
        cout << "  Press 13 : View Sales Summary" << endl;
        cout << "  Press 0  : Logout" << endl;
        cout << "============================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // Route to the appropriate admin function
        if (choice == 1)
            adminAddProduct();
        else if (choice == 2)
            adminViewProducts();
        else if (choice == 3)
            adminUpdateProduct();
        else if (choice == 4)
            adminDeleteProduct();
        else if (choice == 5)
            adminLowStockAlert();
        else if (choice == 6)
            adminSortProductsMenu();
        else if (choice == 7)
            adminSortHistoryMenu();
        else if (choice == 8)
            adminViewCustomersSorted();
        else if (choice == 9)
            adminViewCustomers();
        else if (choice == 10)
            adminUpdateCustomerBalance();
        else if (choice == 11)
            adminDeleteCustomer();
        else if (choice == 12)
            adminViewHistory();
        else if (choice == 13)
            adminSalesSummary();
        else if (choice == 0)
            cout << "\n[+] Admin logged out." << endl;
        else
            cout << "\n[!] Invalid! Enter 0-13." << endl;

    } while (choice != 0);
}

// ============================================================
//                  CUSTOMER MENU LOOP
// ============================================================
void customerMenu()
{
    int choice;

    cout << "\n========== CUSTOMER PORTAL ==========" << endl;
    cout << "  Press 1 : Login" << endl;
    cout << "  Press 2 : Register New Account" << endl;
    cout << "  Press 0 : Back" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 2)
    {
        customerRegister();
        return;
    }
    else if (choice == 0)
    {
        return;
    }
    else if (choice != 1)
    {
        cout << "[!] Invalid choice!" << endl;
        return;
    }

    // Attempt login — returns customer index or -1 if failed
    int custIdx = customerLogin();
    if (custIdx == -1)
        return;

    do
    {
        cout << "\n============================================" << endl;
        cout << "  CUSTOMER MENU  —  " << customerName[custIdx] << endl;
        cout << "  Wallet Balance : Rs " << customerBalance[custIdx] << endl;
        cout << "============================================" << endl;
        cout << "  --- SHOPPING ---" << endl;
        cout << "  Press 1  : Browse All Products" << endl;
        cout << "  Press 2  : Search Product" << endl;
        cout << "  Press 3  : Sort & Browse Products" << endl;
        cout << "  Press 4  : Add Product to Cart" << endl;
        cout << "  Press 5  : View My Cart" << endl;
        cout << "  Press 6  : Remove Item from Cart" << endl;
        cout << "  Press 7  : Checkout & Pay" << endl;
        cout << "  --- MY ACCOUNT ---" << endl;
        cout << "  Press 8  : View My Profile" << endl;
        cout << "  Press 9  : Update My Profile" << endl;
        cout << "  Press 10 : Add Money to Wallet" << endl;
        cout << "  Press 11 : My Purchase History" << endl;
        cout << "  Press 0  : Logout" << endl;
        cout << "============================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // Route to the appropriate customer function
        if (choice == 1)
            customerBrowseProducts();
        else if (choice == 2)
            customerSearchProduct();
        else if (choice == 3)
            customerSortProductsMenu();
        else if (choice == 4)
            customerAddToCart();
        else if (choice == 5)
            customerViewCart();
        else if (choice == 6)
            customerRemoveFromCart();
        else if (choice == 7)
            customerCheckout(custIdx);
        else if (choice == 8)
            customerViewProfile(custIdx);
        else if (choice == 9)
            customerUpdateProfile(custIdx);
        else if (choice == 10)
            customerAddBalance(custIdx);
        else if (choice == 11)
            customerViewHistory(custIdx);
        else if (choice == 0)
            cout << "\n[+] Logged out successfully!" << endl;
        else
            cout << "\n[!] Invalid! Enter 0-11." << endl;

    } while (choice != 0);
}

// ============================================================
//               MAIN FUNCTION — Program Entry Point
// ============================================================
int main()
{

    // Load sample products and customers when program starts
    loadDefaultProducts();
    loadDefaultCustomers();

    int portalChoice;

    do
    {
        // Show the main welcome banner
        printDoubleLine();
        cout << "||       SMART GROCERY STORE MANAGEMENT SYSTEM            ||" << endl;
        cout << "||              Your One-Stop Shop Solution               ||" << endl;
        printDoubleLine();

        cout << "\n  Who are you?" << endl;
        cout << "  Press 1 : Admin" << endl;
        cout << "  Press 2 : Customer" << endl;
        cout << "  Press 0 : Exit" << endl;
        printLine();
        cout << "Enter choice: ";
        cin >> portalChoice;

        if (portalChoice == 1)
            adminMenu();
        else if (portalChoice == 2)
            customerMenu();
        else if (portalChoice == 0)
        {
            printDoubleLine();
            cout << "  Thank you for using Smart Grocery Store System!" << endl;
            cout << "  Goodbye! Have a great day :)" << endl;
            printDoubleLine();
        }
        else
        {
            cout << "[!] Invalid choice! Press 1, 2, or 0." << endl;
        }

    } while (portalChoice != 0);

    return 0;
}
