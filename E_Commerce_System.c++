#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// ================= USER AUTH =================

class User {
public:
    string username;
    string password;

    User() {}
    User(string u, string p) {
        username = u;
        password = p;
    }
};

vector<User> users;

void loadUsers() {
    users.clear();
    ifstream file("users.txt");

    string line;
    while (getline(file, line)) {
        size_t p = line.find(',');
        string u = line.substr(0, p);
        string pass = line.substr(p + 1);

        users.push_back(User(u, pass));
    }
}

void saveUser(User u) {
    ofstream file("users.txt", ios::app);
    file << u.username << "," << u.password << endl;
}

bool login() {
    loadUsers();

    string u, p;
    cout << "\n--- LOGIN ---\n";
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;

    for (auto &user : users) {
        if (user.username == u && user.password == p) {
            cout << "Login Successful!\n";
            return true;
        }
    }

    cout << "Invalid Credentials!\n";
    return false;
}

void registerUser() {
    string u, p;

    cout << "\n--- REGISTER ---\n";
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;

    loadUsers();

    for (auto &user : users) {
        if (user.username == u) {
            cout << "User already exists!\n";
            return;
        }
    }

    saveUser(User(u, p));
    cout << "Registration Successful!\n";
}

// ================= PRODUCT =================

class Product {
public:
    int id;
    string name;
    float price;
    int stock;

    Product() {}
    Product(int i, string n, float p, int s) {
        id = i; name = n; price = p; stock = s;
    }
};

vector<Product> products;

void loadProducts() {
    products.clear();
    ifstream file("products.txt");
    string line;

    while (getline(file, line)) {
        size_t p1 = line.find(',');
        size_t p2 = line.find(',', p1 + 1);
        size_t p3 = line.find(',', p2 + 1);

        int id = stoi(line.substr(0, p1));
        string name = line.substr(p1 + 1, p2 - p1 - 1);
        float price = stof(line.substr(p2 + 1, p3 - p2 - 1));
        int stock = stoi(line.substr(p3 + 1));

        products.push_back(Product(id, name, price, stock));
    }
}

void saveProducts() {
    ofstream file("products.txt");
    for (auto &p : products) {
        file << p.id << "," << p.name << "," << p.price << "," << p.stock << endl;
    }
}

void addProduct() {
    int id, stock;
    string name;
    float price;

    cout << "ID: "; cin >> id;
    cin.ignore();

    cout << "Name: ";
    getline(cin, name);

    cout << "Price: ";
    cin >> price;

    cout << "Stock: ";
    cin >> stock;

    products.push_back(Product(id, name, price, stock));
    saveProducts();

    cout << "Product Added!\n";
}

void viewProducts() {
    loadProducts();

    cout << "\n--- PRODUCTS ---\n";
    for (auto &p : products) {
        cout << p.id << " | " << p.name << " | " << p.price << " | " << p.stock << endl;
    }
}

// ================= CUSTOMER =================

class Customer {
public:
    int id;
    string name;

    Customer() {}
    Customer(int i, string n) {
        id = i; name = n;
    }
};

vector<Customer> customers;

void loadCustomers() {
    customers.clear();
    ifstream file("customers.txt");

    string line;
    while (getline(file, line)) {
        size_t p = line.find(',');
        int id = stoi(line.substr(0, p));
        string name = line.substr(p + 1);

        customers.push_back(Customer(id, name));
    }
}

void saveCustomers() {
    ofstream file("customers.txt");
    for (auto &c : customers) {
        file << c.id << "," << c.name << endl;
    }
}

void addCustomer() {
    int id;
    string name;

    cout << "Customer ID: ";
    cin >> id;
    cin.ignore();

    cout << "Name: ";
    getline(cin, name);

    customers.push_back(Customer(id, name));
    saveCustomers();

    cout << "Customer Added!\n";
}

// ================= ORDER =================

void placeOrder() {
    loadProducts();

    int pid, qty;
    cout << "Product ID: ";
    cin >> pid;

    cout << "Quantity: ";
    cin >> qty;

    for (auto &p : products) {
        if (p.id == pid) {
            if (p.stock >= qty) {
                p.stock -= qty;
                saveProducts();

                ofstream file("orders.txt", ios::app);
                file << pid << "," << qty << "," << (p.price * qty) << endl;

                cout << "Order placed! Total: " << (p.price * qty) << endl;
            } else {
                cout << "Not enough stock!\n";
            }
            return;
        }
    }

    cout << "Product not found!\n";
}

// ================= MENU =================

void menu() {
    int choice;

    do {
        cout << "\n===== E-COMMERCE SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Add Customer\n";
        cout << "4. Place Order\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: addCustomer(); break;
            case 4: placeOrder(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid!\n";
        }

    } while (choice != 0);
}

// ================= MAIN =================

int main() {
    int authChoice;

    cout << "===== WELCOME =====\n";
    cout << "1. Login\n";
    cout << "2. Register\n";
    cout << "Choice: ";
    cin >> authChoice;

    if (authChoice == 2) {
        registerUser();
    }

    if (login()) {
        menu();
    }

    return 0;
}
