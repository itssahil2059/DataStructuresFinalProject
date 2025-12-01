#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// I am using one common tax rate for all items
const double TAX_RATE = 0.0825; // 8.25% sales tax

// STATIONS (ARRAY) 

struct Station {
    int stationId;
    string name;
    string location;
    double totalSales;      // includes tax
    double totalCashDrops;  // money dropped to safe

    Station() {
        stationId = 0;
        name = "";
        location = "";
        totalSales = 0.0;
        totalCashDrops = 0.0;
    }
};

const int MAX_STATIONS = 3;

// I am hard-coding three stations just for demo
void initializeStations(Station stations[]) {
    stations[0].stationId = 0;
    stations[0].name = "Main Street Gas";
    stations[0].location = "Downtown";

    stations[1].stationId = 1;
    stations[1].name = "Highway Convenience";
    stations[1].location = "Highway Exit 5";

    stations[2].stationId = 2;
    stations[2].name = "Neighborhood Mart";
    stations[2].location = "Residential Area";
}

// simple helper to show station list
void showStations(Station stations[]) {
    cout << "\nAvailable Stations:\n";
    for (int i = 0; i < MAX_STATIONS; i++) {
        cout << "  " << stations[i].stationId << ") "
             << stations[i].name << " - " << stations[i].location << endl;
    }
}

//  PRODUCTS (LINKED LIST)

struct Product {
    int id;
    string name;
    double price;
};

struct ProductNode {
    Product data;
    ProductNode* next;

    ProductNode(Product p) {
        data = p;
        next = nullptr;
    }
};

// This class stores all products in a singly linked list
class ProductList {
private:
    ProductNode* head;

public:
    ProductList() {
        head = nullptr;
    }

    ~ProductList() {
        ProductNode* curr = head;
        while (curr != nullptr) {
            ProductNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // add new product at the end of the list
    void addProduct(Product p) {
        ProductNode* newNode = new ProductNode(p);

        if (head == nullptr) {
            head = newNode;
        } else {
            ProductNode* curr = head;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = newNode;
        }
        cout << "Product added.\n";
    }

    // remove product by id, returns true if removed
    bool removeProduct(int id) {
        if (head == nullptr) {
            return false;
        }

        // deleting first node
        if (head->data.id == id) {
            ProductNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        ProductNode* curr = head;
        ProductNode* prev = nullptr;

        while (curr != nullptr && curr->data.id != id) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) {
            return false; // not found
        }

        prev->next = curr->next;
        delete curr;
        return true;
    }

    // search product by id and return pointer to it
    Product* findProduct(int id) {
        ProductNode* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    // show all products in inventory
    void displayProducts() {
        if (head == nullptr) {
            cout << "No products in inventory.\n";
            return;
        }

        cout << "\n--- Product Inventory (Linked List) ---\n";
        ProductNode* curr = head;
        cout << left << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(10) << "Price\n";
        cout << "----------------------------------------\n";
        while (curr != nullptr) {
            cout << left << setw(8) << curr->data.id
                 << setw(20) << curr->data.name
                 << "$" << fixed << setprecision(2) << curr->data.price << endl;
            curr = curr->next;
        }
    }
};

//  CUSTOMERS (QUEUE) 

const int MAX_CART_ITEMS = 10;

struct CartItem {
    int productId;
    int quantity;
};

struct Customer {
    int customerId;
    string name;
    int stationId;                 // which station they are at
    CartItem cart[MAX_CART_ITEMS]; // simple fixed-size cart
    int cartSize;

    Customer() {
        customerId = 0;
        name = "";
        stationId = 0;
        cartSize = 0;
    }
};

struct CustomerNode {
    Customer data;
    CustomerNode* next;

    CustomerNode(Customer c) {
        data = c;
        next = nullptr;
    }
};

// This queue keeps customers in FIFO order
class CustomerQueue {
private:
    CustomerNode* front;
    CustomerNode* rear;

public:
    CustomerQueue() {
        front = nullptr;
        rear = nullptr;
    }

    ~CustomerQueue() {
        CustomerNode* curr = front;
        while (curr != nullptr) {
            CustomerNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return front == nullptr;
    }

    // add customer at the end
    void enqueue(Customer c) {
        CustomerNode* temp = new CustomerNode(c);
        if (isEmpty()) {
            front = temp;
            rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }
        cout << "Customer added to queue.\n";
    }

    // remove first customer from the queue
    bool dequeue(Customer &served) {
        if (isEmpty()) {
            return false;
        }

        CustomerNode* temp = front;
        served = temp->data;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        return true;
    }

    void displayQueue() {
        if (isEmpty()) {
            cout << "No customers in queue.\n";
            return;
        }

        cout << "\n--- Customers Waiting in Queue ---\n";
        CustomerNode* curr = front;
        while (curr != nullptr) {
            cout << "ID: " << curr->data.customerId
                 << ", Name: " << curr->data.name
                 << ", Station: " << curr->data.stationId << endl;
            curr = curr->next;
        }
    }
};

//  CASH DROPS (STACK) 

struct CashDrop {
    int stationId;
    double amount;
    string note;
};

struct CashDropNode {
    CashDrop data;
    CashDropNode* next;

    CashDropNode(CashDrop c) {
        data = c;
        next = nullptr;
    }
};

// This stack keeps most recent cash drops on top
class CashDropStack {
private:
    CashDropNode* top;

public:
    CashDropStack() {
        top = nullptr;
    }

    ~CashDropStack() {
        CashDropNode* curr = top;
        while (curr != nullptr) {
            CashDropNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void push(CashDrop c) {
        CashDropNode* temp = new CashDropNode(c);
        temp->next = top;
        top = temp;
        cout << "Cash drop recorded.\n";
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "No cash drops recorded yet.\n";
            return;
        }

        cout << "\n--- Cash Drops (most recent first, Stack) ---\n";
        CashDropNode* curr = top;
        while (curr != nullptr) {
            cout << "Station " << curr->data.stationId
                 << " | Amount: $" << fixed << setprecision(2) << curr->data.amount
                 << " | Note: " << curr->data.note << endl;
            curr = curr->next;
        }
    }
};

//  MENUS 

void showMainMenu() {
    cout << "\n===== Multi-Store Management System (Prototype) =====\n";
    cout << "1. Manage Products (Linked List)\n";
    cout << "2. Manage Customers (Queue + Billing)\n";
    cout << "3. Cash Drops & Notes (Stack)\n";
    cout << "4. Boss Summary (All Stations)\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

void showProductMenu() {
    cout << "\n--- Product Management ---\n";
    cout << "1. Add Product\n";
    cout << "2. Remove Product\n";
    cout << "3. Display All Products\n";
    cout << "0. Back to Main Menu\n";
    cout << "Enter choice: ";
}

void showCustomerMenu() {
    cout << "\n--- Customer Management ---\n";
    cout << "1. Add Customer to Queue\n";
    cout << "2. Serve Next Customer (Billing)\n";
    cout << "3. Display Waiting Customers\n";
    cout << "0. Back to Main Menu\n";
    cout << "Enter choice: ";
}

void showCashDropMenu() {
    cout << "\n--- Cash Drops & Notes ---\n";
    cout << "1. Add Cash Drop\n";
    cout << "2. View All Cash Drops\n";
    cout << "0. Back to Main Menu\n";
    cout << "Enter choice: ";
}

void showBossSummary(Station stations[]) {
    cout << "\n=== Boss Summary Across All Stations ===\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < MAX_STATIONS; i++) {
        cout << "Station: " << stations[i].name
             << " (" << stations[i].location << ")\n";
        cout << "  Total Sales (with tax): $" << stations[i].totalSales << endl;
        cout << "  Total Cash Drops:       $" << stations[i].totalCashDrops << endl;
        cout << "----------------------------------------\n";
    }
}

//  SUBMENU LOGIC 

// menu for adding/removing/showing products
void handleProductMenu(ProductList &inventory) {
    int choice = -1;

    while (choice != 0) {
        showProductMenu();
        cin >> choice;

        if (choice == 1) {
            Product p;
            cout << "Enter product ID: ";
            cin >> p.id;
            cout << "Enter product name (no spaces): ";
            cin >> p.name;
            cout << "Enter price: ";
            cin >> p.price;
            inventory.addProduct(p);
        } else if (choice == 2) {
            int id;
            cout << "Enter product ID to remove: ";
            cin >> id;
            if (inventory.removeProduct(id)) {
                cout << "Product removed.\n";
            } else {
                cout << "Product not found.\n";
            }
        } else if (choice == 3) {
            inventory.displayProducts();
        } else if (choice == 0) {
            cout << "Returning to main menu...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

// menu for customer queue and billing
void handleCustomerMenu(ProductList &inventory,
                        CustomerQueue &queue,
                        Station stations[]) {
    int choice = -1;

    while (choice != 0) {
        showCustomerMenu();
        cin >> choice;

        if (choice == 1) {
            Customer c;
            cout << "Enter customer ID: ";
            cin >> c.customerId;
            cout << "Enter customer name (no spaces): ";
            cin >> c.name;

            showStations(stations);
            cout << "Enter station ID where customer is: ";
            cin >> c.stationId;

            int itemCount;
            cout << "How many items in cart (max " << MAX_CART_ITEMS << ")? ";
            cin >> itemCount;

            if (itemCount < 0) itemCount = 0;
            if (itemCount > MAX_CART_ITEMS) itemCount = MAX_CART_ITEMS;

            c.cartSize = itemCount;

            for (int i = 0; i < itemCount; i++) {
                cout << "Item " << (i + 1) << " - Enter product ID: ";
                cin >> c.cart[i].productId;
                cout << "Quantity: ";
                cin >> c.cart[i].quantity;
            }

            queue.enqueue(c);

        } else if (choice == 2) {
            if (queue.isEmpty()) {
                cout << "Queue is empty. No customer to serve.\n";
            } else {
                Customer served;
                bool ok = queue.dequeue(served);
                if (!ok) {
                    cout << "Error: could not dequeue.\n";
                } else {
                    cout << "\n--- Serving Customer & Printing Receipt ---\n";
                    cout << "Customer ID: " << served.customerId
                         << ", Name: " << served.name << endl;
                    cout << "Station: " << stations[served.stationId].name
                         << " (" << stations[served.stationId].location << ")\n";

                    double subtotal = 0.0;

                    cout << left << setw(8) << "ProdID"
                         << setw(15) << "Name"
                         << setw(10) << "Qty"
                         << setw(10) << "Price"
                         << setw(10) << "LineTotal" << endl;
                    cout << "------------------------------------------------------\n";

                    for (int i = 0; i < served.cartSize; i++) {
                        CartItem item = served.cart[i];
                        Product* prod = inventory.findProduct(item.productId);

                        if (prod != nullptr) {
                            double lineTotal = prod->price * item.quantity;
                            subtotal += lineTotal;
                            cout << left << setw(8) << prod->id
                                 << setw(15) << prod->name
                                 << setw(10) << item.quantity
                                 << "$" << setw(9) << fixed << setprecision(2) << prod->price
                                 << "$" << fixed << setprecision(2) << lineTotal << endl;
                        } else {
                            cout << "Product ID " << item.productId
                                 << " not found in inventory. Skipped.\n";
                        }
                    }

                    cout << "------------------------------------------------------\n";

                    // tax and total
                    double taxAmount = subtotal * TAX_RATE;
                    double totalWithTax = subtotal + taxAmount;

                    cout << "SUBTOTAL: $" << fixed << setprecision(2) << subtotal << endl;
                    cout << "TAX (" << TAX_RATE * 100 << "%): $"
                         << fixed << setprecision(2) << taxAmount << endl;
                    cout << "TOTAL (WITH TAX): $"
                         << fixed << setprecision(2) << totalWithTax << endl;

                    // update sales for that station
                    if (served.stationId >= 0 && served.stationId < MAX_STATIONS) {
                        stations[served.stationId].totalSales += totalWithTax;
                    }
                }
            }

        } else if (choice == 3) {
            queue.displayQueue();
        } else if (choice == 0) {
            cout << "Returning to main menu...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

// menu for cash drops stack
void handleCashDropMenu(CashDropStack &stack, Station stations[]) {
    int choice = -1;

    while (choice != 0) {
        showCashDropMenu();
        cin >> choice;

        if (choice == 1) {
            CashDrop c;
            showStations(stations);
            cout << "Enter station ID for cash drop: ";
            cin >> c.stationId;

            cout << "Enter amount: ";
            cin >> c.amount;

            cout << "Enter note (one word or_no_spaces): ";
            cin >> c.note;

            stack.push(c);

            if (c.stationId >= 0 && c.stationId < MAX_STATIONS) {
                stations[c.stationId].totalCashDrops += c.amount;
            }

        } else if (choice == 2) {
            stack.displayAll();
        } else if (choice == 0) {
            cout << "Returning to main menu...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

//  MAIN 

int main() {
    Station stations[MAX_STATIONS];
    initializeStations(stations);

    ProductList inventory;
    CustomerQueue customerQueue;
    CashDropStack cashDrops;

    int choice = -1;

    cout << "Prototype inspired by real multi-store / gas station business.\n";

    while (choice != 0) {
        showMainMenu();
        cin >> choice;

        if (choice == 1) {
            handleProductMenu(inventory);
        } else if (choice == 2) {
            handleCustomerMenu(inventory, customerQueue, stations);
        } else if (choice == 3) {
            handleCashDropMenu(cashDrops, stations);
        } else if (choice == 4) {
            showBossSummary(stations);
        } else if (choice == 0) {
            cout << "Exiting program...\n";
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
