#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <iomanip>

using namespace std;

struct IngredAmount {
    string name;
    int grams;
};

class Ingredient {
public:
    string name;
    int stockGrams;
    double pricePerKg;
    Ingredient() {}
    Ingredient(string n, int grams, double p) : name(n), stockGrams(grams), pricePerKg(p) {}
};

class Stock {
    vector<Ingredient> items;
public:
    void addOrIncrease(const string& name, int grams, double pricePerKg) {
        for (auto& it : items) {
            if (it.name == name) {
                it.stockGrams += grams;
                it.pricePerKg = pricePerKg;
                return;
            }
        }
        items.push_back(Ingredient(name, grams, pricePerKg));
    }
    bool consume(const string& name, int grams) {
        for (auto& it : items) {
            if (it.name == name) {
                if (it.stockGrams >= grams) {
                    it.stockGrams -= grams;
                    return true;
                }
                return false;
            }
        }
        return false;
    }



    int available(const string& name) {
        for (auto& it : items) if (it.name == name) return it.stockGrams;
        return 0;
    }
    vector<Ingredient> getItems() const { return items; }
    void save(const string& fname) {
        ofstream f(fname);
        for (auto& it : items) f << it.name << "#" << it.stockGrams << "#" << it.pricePerKg << "\n";
        f.close();
    }
    void load(const string& fname) {
        items.clear();
        ifstream f(fname);
        if (!f.is_open()) return;
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            string n; int g; double p;
            int stage = 0; string cur;
            for (char c : line) {
                if (c == '#') {
                    if (stage == 0) n = cur;
                    else if (stage == 1) g = stoi(cur);
                    cur = ""; stage++; continue;
                }
                cur.push_back(c);
            }
            p = stod(cur);
            items.push_back(Ingredient(n, g, p));
        }
        f.close();
    }

};




class Meal {
public:
    string name;
    string info;
    vector<IngredAmount> recipe;
    Meal() {}
    Meal(const string& n, const string& i) : name(n), info(i) {}
    void addIngredient(const string& iname, int grams) {
        recipe.push_back(IngredAmount{ iname, grams });
    }
};

class Menu {
    vector<Meal> meals;
public:
    void addMeal(const Meal& m) { meals.push_back(m); }
    vector<Meal> getMeals() const { return meals; }
    Meal* findMeal(const string& name) {
        for (auto& m : meals) if (m.name == name) return &m;
        return nullptr;
    }
    void save(const string& fname) {
        ofstream f(fname);
        for (auto& m : meals) {
            f << "MEAL#" << m.name << "#" << m.info << "\n";
            for (auto& r : m.recipe) f << r.name << "#" << r.grams << "\n";
            f << "END\n";
        }
        f.close();
    }
    void load(const string& fname) {
        meals.clear();
        ifstream f(fname);
        if (!f.is_open()) return;
        string line;
        Meal cur;
        while (getline(f, line)) {
            if (line.empty()) continue;
            if (line.rfind("MEAL#", 0) == 0) {
                string tmp = line.substr(5);
                size_t pos = tmp.find("#");
                string nm = tmp.substr(0, pos);
                string inf = tmp.substr(pos + 1);
                cur = Meal(nm, inf);
            }
            else if (line == "END") {
                meals.push_back(cur);
            }
            else {
                size_t pos = line.find("#");
                string iname = line.substr(0, pos);
                int g = stoi(line.substr(pos + 1));
                cur.addIngredient(iname, g);
            }
        }
        f.close();
    }



};

struct CartItem {
    string mealName;
    vector<IngredAmount> recipeModified;
};

class User {
public:
    string username;
    string password;
    vector<string> history;
    User() {}
    User(const string& u, const string& p) : username(u), password(p) {}
};

class UserDB {
    vector<User> users;
public:
    bool registerUser(const string& u, const string& p) {
        for (auto& x : users) if (x.username == u) return false;
        users.push_back(User(u, p));
        return true;
    }
    User* login(const string& u, const string& p) {
        for (auto& x : users) if (x.username == u && x.password == p) return &x;
        return nullptr;
    }
    void save(const string& fname) {
        ofstream f(fname);
        for (auto& u : users) {
            f << u.username << "#" << u.password << "\n";
        }
        f.close();
    }

    void load(const string& fname) {
        users.clear();
        ifstream f(fname);
        if (!f.is_open()) return;
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            size_t pos = line.find("#");
            string un = line.substr(0, pos);
            string pw = line.substr(pos + 1);
            users.push_back(User(un, pw));
        }
        f.close();
    }

};



class Restaurant {
    Stock stock;
    Menu menu;
    UserDB users;
    double budget;
public:
    Restaurant() { budget = 0; }
    void loadAll() {
        stock.load("stock.txt");
        menu.load("menu.txt");
        users.load("users.txt");
        ifstream f("budget.txt");
        if (f.is_open()) { f >> budget; f.close(); }
    }
    void saveAll() {
        stock.save("stock.txt");
        menu.save("menu.txt");
        users.save("users.txt");
        ofstream f("budget.txt"); f << budget; f.close();
    }
    void adminAddStock(const string& name, int grams, double pricePerKg) {
        double cost = (grams / 1000.0) * pricePerKg;
        budget -= cost;
        stock.addOrIncrease(name, grams, pricePerKg);
        logEvent("Admin added stock: " + name + " " + to_string(grams) + "g");
    }
    void adminAddMeal(const Meal& m) {
        menu.addMeal(m);
        logEvent("Admin added meal: " + m.name);
    }
    void showStock() {
        auto items = stock.getItems();
        cout << "Sklad:\n";
        for (auto& it : items) cout << it.name << " : " << it.stockGrams << " g, price/kg " << it.pricePerKg << "\n";
    }
    void showMenu() {
        auto ms = menu.getMeals();
        cout << "Menu:\n";
        for (auto& m : ms) {
            cout << "- " << m.name << " : " << m.info << "\n";
            cout << "  recipe: ";
            for (auto& r : m.recipe) cout << r.name << "(" << r.grams << "g) ";
            cout << "\n";
        }
    }
    bool registerUser(const string& u, const string& p) {
        bool ok = users.registerUser(u, p);
        if (ok) users.save("users.txt");
        return ok;
    }
    User* loginUser(const string& u, const string& p) { return users.login(u, p); }
    bool canPrepareMeal(const Meal& m) {
        for (auto& r : m.recipe) {
            if (stock.available(r.name) < r.grams) return false;
        }
        return true;
    }
    bool checkoutAndPay(User& u, const vector<CartItem>& cart) {
        double total = 0;
        for (auto& ci : cart) {
            for (auto& ra : ci.recipeModified) {
                if (stock.available(ra.name) < ra.grams) return false;
                auto stk = stock.getItems();
                for (auto& s : stk) {
                    if (s.name == ra.name) { total += (ra.grams / 1000.0) * s.pricePerKg; break; }
                }
            }
        }
        cout << "Total to pay: " << fixed << setprecision(2) << total << " AZN. Confirm pay? (y/n): ";
        char c; cin >> c;
        if (c != 'y') return false;
        for (auto& ci : cart) {
            for (auto& ra : ci.recipeModified) stock.consume(ra.name, ra.grams);
        }
        budget += total;
        time_t now = time(nullptr);
        u.history.push_back("Order paid " + to_string((long)now) + " total " + to_string(total));
        saveAll();
        logEvent("User bought order, total " + to_string(total));
        return true;
    }

    Meal* findMeal(const string& name) { return menu.findMeal(name); }
    void logEvent(const string& s) {
        ofstream f("log.txt", ios::app);
        time_t t = time(nullptr);
        f << t << "#" << s << "\n";
        f.close();
    }


    double getBudget() const { return budget; }
    Stock& getStock() { return stock; }
    Menu& getMenu() { return menu; }
};

void adminPanel(Restaurant& r) {
    bool running = true;
    while (running) {
        cout << "\n--- ADMIN PANEL ---\n1) Show stock\n2) Add stock\n3) Show menu\n4) Add meal\n5) Save & Exit admin\nChoose: ";
        int ch;
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
        cin.ignore();
        if (ch == 1) r.showStock();
        else if (ch == 2) {
            string in; int g; double p;
            cout << "Ingredient name: "; getline(cin, in);
            cout << "Grams to add: "; cin >> g;
            cout << "Price per kg: "; cin >> p; cin.ignore();
            r.adminAddStock(in, g, p);
            cout << "Added.\n";
        }


        else if (ch == 3) r.showMenu();
        else if (ch == 4) {
            string name, info; int k;
            cout << "Meal name: "; getline(cin, name);
            cout << "Info: "; getline(cin, info);
            Meal m(name, info);
            cout << "How many recipe items? "; cin >> k; cin.ignore();
            for (int i = 0; i < k; i++) {
                string in; int g; cout << "Ingredient name: "; getline(cin, in);
                cout << "Grams: "; cin >> g; cin.ignore();
                m.addIngredient(in, g);
            }
            r.adminAddMeal(m);
            cout << "Meal added.\n";
        }
        else if (ch == 5) {
            r.saveAll();
            running = false;
        }
        else cout << "Wrong choice.\n";
    }
}

void userPanel(Restaurant& r) {
    cout << "Register or Login? (r/l): ";
    char c; cin >> c; cin.ignore();
    User* u = nullptr;
    if (c == 'r') {
        string un, pw;
        cout << "username: "; getline(cin, un);
        cout << "password: "; getline(cin, pw);
        if (!r.registerUser(un, pw)) { cout << "User exists.\n"; return; }
        u = r.loginUser(un, pw);
    }
    else {
        string un, pw;
        cout << "username: "; getline(cin, un);
        cout << "password: "; getline(cin, pw);
        u = r.loginUser(un, pw);
        if (!u) { cout << "Invalid login\n"; return; }
    }
    vector<CartItem> cart;
    while (true) {
        cout << "\n--- USER PANEL ---\n1) Show menu\n2) Add meal to cart\n3) Show cart\n4) Checkout\n5) Exit\nChoose: ";
        int ch; cin >> ch; cin.ignore();
        if (ch == 1) r.showMenu();
        else if (ch == 2) {
            string mname;
            cout << "Meal name: "; getline(cin, mname);
            Meal* m = r.findMeal(mname);
            if (!m) { cout << "Meal not found\n"; continue; }
            CartItem ci; ci.mealName = m->name;
            cout << "Modify ingredients? (y/n): ";
            char q; cin >> q; cin.ignore();
            if (q == 'y') {
                for (auto& r0 : m->recipe) {
                    cout << r0.name << " default " << r0.grams << "g, new grams (-1 keep): ";
                    int x; cin >> x; cin.ignore();
                    if (x == -1) ci.recipeModified.push_back(r0);
                    else ci.recipeModified.push_back(IngredAmount{ r0.name, x });
                }
            }
            else for (auto& r0 : m->recipe) ci.recipeModified.push_back(r0);
            bool ok = true;
            for (auto& ra : ci.recipeModified)
                if (r.getStock().available(ra.name) < ra.grams) { ok = false; cout << "Not enough " << ra.name << "\n"; }
            if (!ok) { cout << "Cannot add.\n"; continue; }
            cart.push_back(ci);
            cout << "Added to cart.\n";
        }
        else if (ch == 3) {
            cout << "Cart:\n";
            for (size_t i = 0; i < cart.size(); i++) {
                cout << i + 1 << ") " << cart[i].mealName << " : ";
                for (auto& ra : cart[i].recipeModified) cout << ra.name << "(" << ra.grams << "g) ";
                cout << "\n";
            }
        }
        else if (ch == 4) {
            if (cart.empty()) { cout << "Empty\n"; continue; }
            if (r.checkoutAndPay(*u, cart)) { cout << "Paid.\n"; cart.clear(); }
            else cout << "Failed.\n";
        }
        else break;
    }
}



int main() {
    Restaurant r;
    r.loadAll();
    while (true) {
        cout << "\n--- RESTAURANT MAIN ---\n1) Admin panel\n2) User panel\n3) Show budget\n4) Save & Exit\nChoose: ";
        int ch; cin >> ch; cin.ignore();
        if (ch == 1) adminPanel(r);
        else if (ch == 2) userPanel(r);
        else if (ch == 3) cout << "Budget: " << fixed << setprecision(2) << r.getBudget() << " AZN\n";
        else { r.saveAll(); break; }
    }
    return 0;
}
