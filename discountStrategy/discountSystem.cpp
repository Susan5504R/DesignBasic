#include<bits/stdc++.h>
using namespace std;


class Item {
    public:
    int itemID;
    string itemName;
    double cost;

};
class DiscountStrategies{
    public:
    virtual double applyDiscount(double amount) = 0;
    virtual ~DiscountStrategies() = default;
};
class PercentDiscount : public DiscountStrategies {
    public:
    double percentage = 0.0;
    void setPercentage (double percentage) {
        this->percentage = percentage;
    }
    double applyDiscount (double amount) override {
        double payable = amount - (this->percentage * amount);
        return payable;
    }
};
class FlatDiscount : public DiscountStrategies{
    public:
    double flatDiscount = 0.0;
    void setFlatDiscount(double flat) {
        this->flatDiscount = flat;
    }
    double applyDiscount (double amount) override {
        return max (0.0 , amount - flatDiscount);
    }
};
class NoDiscount : public DiscountStrategies{
    public:
    double applyDiscount (double amount) override {
        return amount;
    }
};
class SeasonDiscount : public DiscountStrategies{
    public:
    int currSeason = 1;
    map<int , double> seasonToDiscountMap;
    SeasonDiscount() {
        seasonToDiscountMap[0] = 100;
        seasonToDiscountMap[1] = 0;
        seasonToDiscountMap[2] = 20;
        seasonToDiscountMap[3] = 20;
    }
    void setSeason(int season) {
        if (season > 3 || season < 0) {
            this->currSeason = 1; //default discount is 0 rs
            return;
        }
        this->currSeason = season;
    }
    double applyDiscount(double amount) override {
        double seasonOff = seasonToDiscountMap[this->currSeason];
        return max (0.0 , amount - seasonOff);
    }
};

class DiscountFactory {
    public :
    DiscountStrategies* createDiscountType(string selectedDiscount) {
        if (selectedDiscount == "FLAT") return new FlatDiscount();
        else if (selectedDiscount == "SEASON") return new SeasonDiscount();
        else if (selectedDiscount == "PERCENT") return new PercentDiscount();
        else return new NoDiscount();
    }
};

class Cart {
    public:
    vector<Item*> items;
    DiscountFactory* df = new DiscountFactory();
    DiscountStrategies* ds = new NoDiscount();
    void addItem(Item* i) {
        items.push_back(i);
    }
    void deleteItem(Item* i) {
        //logic not written here for simplicity-> simple traversal works
    }
    void updateDisType(string selectedDisType) {
        ds = df->createDiscountType(selectedDisType);
    }
    double calculateFinalPrice () {
        double sum = 0.0;
        for (auto i : items) {
            sum += i->cost;
        }
        sum = ds->applyDiscount(sum);
        return sum;
    }
};

class User {
    int userID;
    string userName;
    Cart* cart = new Cart();

    public:
    string selectDiscountType() {
        string response;
        cout << "Prompting user : " << userID << " " << userName << " to select discount type.... from options : \n 1.FLAT \n 2.SEASON \n3.PERCENT \n 4.NONE" << endl;
        cin >> response;
        return response;
    }
    void buyItemsInCart() {
        string selectedDiscount = this->selectDiscountType();
        cart->updateDisType(selectedDiscount);
        cout << "Buying items in the cart..." << endl; 
        double finalPrice = cart->calculateFinalPrice();
        cout << "Your total bill is : " << finalPrice << endl;
    }
};
