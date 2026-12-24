 // ONLINE SHOPPING CART (short version)
// Concepts: classes/objects, constructors, destructor, inheritance,
//           virtual + pure virtual function, pointers with new/delete,
//           arrays, manipulators (setw), file handling
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std; v

// ---------- Base class (abstract because of the pure virtual function) ----------
class Product
{
protected:
    int id, stock;
    char name[30];
    float price;

public:
    Product(int i, char n[], float p, int s)
    {
        id = i;
        strcpy(name, n);
        price = p;
        stock = s;
    }
    virtual ~Product() {}

    virtual float discount() = 0; // every category gives its own discount %

    float finalPrice() { return price - price * discount() / 100; }//Calculates the final price of a product after applying its discount.
    int getId() { return id; }//Returns the product's ID.
    char *getName() { return name; }//Returns the product's name.
    int getStock() { return stock; }//Returns the product's stock quantity.
    void reduceStock(int q) { stock -= q; }//Reduces the product's stock by the specified quantity.

    void show()
    {
        cout << setw(6) << id << setw(15) << name << setw(10) << price
             << setw(6) << discount() << "%" << setw(7) << stock << endl;
    }
};

// ---------- Derived classes ----------
class Electronics : public Product
{
public:
    Electronics(int i, char n[], float p, int s) : Product(i, n, p, s) {}
    float discount() { return 10; }
};

class Clothing : public Product
{ 
public:
    Clothing(int i, char n[], float p, int s) : Product(i, n, p, s) {}
    float discount() { return 20; }
};

class Grocery : public Product
{
public:
    Grocery(int i, char n[], float p, int s) : Product(i, n, p, s) {}
    float discount() { return 5; }
}; 
  
// ---------- Cart ----------
class Cart
{
    Product *item[20];    
    int qty[20];
    int n;

public:
    Cart() { n = 0; }

    void add(Product *p, int q)
    {
        if (n == 20 || q <= 0 || q > p->getStock())
        {
            cout << "Cannot add (check quantity / stock).\n";
            return;
        }
        item[n] = p;
        qty[n] = q;
        n++;
        p->reduceStock(q); // stock is reserved when added
        cout << "Added to cart.\n";
    }

    float show() // prints the cart and returns the total
    {
        float total = 0;
        for (int i = 0; i < n; i++)
        {
            float amt = item[i]->finalPrice() * qty[i];
            cout << setw(15) << item[i]->getName() << " x" << setw(3) << qty[i]
                 << setw(12) << amt << endl;
            total += amt;
        }
        cout << "TOTAL: Rs. " << total << endl;
        return total;
    }

    void checkout()
    {
        if (n == 0)
        {
            cout << "Cart is empty.\n";
            return;
        }
        float total = show();

        ofstream out;
        out.open("orders.txt", ios::app); // append, so old orders stay
        out << fixed << setprecision(2);
        out << "Order: " << n << " items, total Rs. " << total << "\n";
        out.close();

        n = 0; // empty the cart
        cout << "Order placed. Thank you!\n";
    }
};

// ---------- Read old orders from the file ----------
void showOrders()
{
    ifstream in("orders.txt");
    if (!in)
    {
        cout << "No orders yet.\n";
        return;
    }
    char line[100];
    while (in.getline(line, 100))
        cout << line << endl;
}

int main()
{
    cout << fixed << setprecision(2);

    char names[6][30] = {"Laptop", "Headphones", "T-Shirt", "Jeans", "Rice 5kg", "Cooking Oil"};
    float prices[6] = {85000, 3500, 1200, 2500, 900, 400};
    int stocks[6] = {5, 20, 30, 15, 40, 25};

    // base class pointers can point to any derived class object
    Product *p[6];
    for (int i = 0; i < 6; i++)
    {
        if (i < 2)
            p[i] = new Electronics(101 + i, names[i], prices[i], stocks[i]);
        else if (i < 4)
            p[i] = new Clothing(101 + i, names[i], prices[i], stocks[i]);
        else
            p[i] = new Grocery(101 + i, names[i], prices[i], stocks[i]);
    }

    Cart cart;
    int ch, id, q;
    do
    {
        cout << "\n1. View products\n2. Add to cart\n3. View cart\n"
             << "4. Checkout\n5. Past orders\n0. Exit\nChoice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << setw(6) << "ID" << setw(15) << "NAME" << setw(10) << "PRICE"
                 << setw(7) << "DISC" << setw(7) << "STOCK" << endl;
            for (int i = 0; i < 6; i++)
                p[i]->show(); // virtual function: calls the right discount()
        }
        else if (ch == 2)
        {
            cout << "Product ID and quantity: ";
            cin >> id >> q;
            int found = 0;
            for (int i = 0; i < 6; i++)
                if (p[i]->getId() == id)
                {
                    cart.add(p[i], q);
                    found = 1;
                }
            if (!found)
                cout << "Invalid product ID.\n";
        }
        else if (ch == 3)
            cart.show();
        else if (ch == 4)
            cart.checkout();
        else if (ch == 5)
            showOrders();
    } while (ch != 0);

    for (int i = 0; i < 6; i++)
        delete p[i]; // free memory made with new
    return 0;
}
