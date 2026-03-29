#include <iostream>
using namespace std;

class MenuItem{
    private:
    string name;
    float price;

    public:
    MenuItem(string n = "", float p = 0.0) : name(n), price(p) {}

    float getPrice() const {return price;}
    string getName() const {return name;}
};

class Order{
    private:
    int orderID;
    MenuItem items[3];
    int itemCount;

    public:

    Order(int id = 0) : orderID(id), itemCount(0) {}

    void additem(const MenuItem& item){
        if(itemCount < 3){
            items[itemCount++] = item;
        }
        else{
            cout << "Cannot add more than 3 items to an order" << endl;
        }
    }

    float CalculateOrderTotal(){
        float total = 0.0;

        for(int i=0; i<itemCount; i++){
            total += items[i].getPrice();
        }
        return total;
    }

    void displayOrder(){
        cout << "Order " << orderID<< ":" << endl;
        for(int i=0; i<itemCount; i++){
            cout << items[i].getName() << " - $" << items[i].getPrice() << endl;
        }
    }    
};

class Table{
    private:
    int tableNumber;
    Order orders[4];
    int orderCount;

    public:
    Table(int TN = 0) : tableNumber(TN), orderCount(0){}

    void addOrder(const Order& order){
        if(orderCount < 4){
            orders[orderCount++] = order;
        }
        else{
            cout << "Cannot add more than 4 orders to a table" << endl;
        }

    }

    float calculateTotalBill(){
        float total =0;
        for(int i =0; i < orderCount; i++){
            total += orders[i].CalculateOrderTotal();
        }
        return total;
    }

    void displaytableInfo(){
        cout << "Table " << tableNumber << " Orders:" <<endl;
        for (int i = 0; i < orderCount; i++)
        {
            orders[i].displayOrder();
        }
        cout << "Total Bill for Table " << tableNumber << " : " << calculateTotalBill() << endl;
        }
    };

int main(){
    Table table1(1);

    Order order1(101);
    order1.additem(MenuItem("Burger", 12.5));
    order1.additem(MenuItem("Fries", 4.0));

    Order order2(102);
    order2.additem(MenuItem("Pizza", 18.0));

    table1.addOrder(order1);
    table1.addOrder(order2);

    table1.displaytableInfo();

    return 0;
}
