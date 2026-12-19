#include <bits/stdc++.h>
using namespace std;


enum class PaymentStatus {
    PENDING,
    SUCCESSFUL,
    FAILED
};

enum class PaymentMethod {
    UPI,
    CARD,
    NET_BANKING
};

string getStatusName(PaymentStatus status) {
    switch (status) {
        case PaymentStatus::PENDING:
            return "PENDING";
        case PaymentStatus::SUCCESSFUL:
            return "SUCCESSFUL";
        case PaymentStatus::FAILED:
            return "FAILED";
    }
    return "UNKNOWN";
}

string getMethodName(PaymentMethod method) {
    switch (method) {
        case PaymentMethod::UPI:
            return "UPI";
        case PaymentMethod::CARD:
            return "CARD";
        case PaymentMethod::NET_BANKING:
            return "NET BANKING";
    }
    return "UNKNOWN";
}


class PaymentDetails {
private:
    static int nextTransactionId;

    int transactionId;
    int amount;
    PaymentStatus payStatus;
    PaymentMethod method;

public:
    PaymentDetails(int amount, PaymentMethod method)
        : transactionId(nextTransactionId++),
          amount(amount),
          payStatus(PaymentStatus::PENDING),
          method(method) {}

    int getTransactionId() const {
        return transactionId;
    }

    int getAmount() const {
        return amount;
    }

    PaymentStatus getStatus() const {
        return payStatus;
    }

    PaymentMethod getMethod() const {
        return method;
    }

    void setStatus(PaymentStatus status) {
        payStatus = status;
    }
};

// Static member definition
int PaymentDetails::nextTransactionId = 1;


class PaymentSystem {
public:
    virtual PaymentStatus processPayment(
        const PaymentDetails& details
    ) = 0;

    virtual ~PaymentSystem() = default;
};


class UPIPayment : public PaymentSystem {
public:
    PaymentStatus processPayment(
        const PaymentDetails& details
    ) override {

        cout << "\nProcessing UPI payment...\n";

        cout << "Amount: Rs. "
             << details.getAmount() << "\n";

        // Simulating UPI gateway response
        cout << "UPI payment processed successfully!\n";

        return PaymentStatus::SUCCESSFUL;
    }
};


class CardPayment : public PaymentSystem {
public:
    PaymentStatus processPayment(
        const PaymentDetails& details
    ) override {

        cout << "\nProcessing Card payment...\n";

        cout << "Amount: Rs. "
             << details.getAmount() << "\n";

        // Simulating Card gateway response
        cout << "Card payment processed successfully!\n";

        return PaymentStatus::SUCCESSFUL;
    }
};


class NetBanking : public PaymentSystem {
public:
    PaymentStatus processPayment(
        const PaymentDetails& details
    ) override {

        cout << "\nProcessing Net Banking payment...\n";

        cout << "Amount: Rs. "
             << details.getAmount() << "\n";

        // Simulating bank gateway response
        cout << "Net Banking payment processed successfully!\n";

        return PaymentStatus::SUCCESSFUL;
    }
};


class PaymentStratFactory {
public:

    unique_ptr<PaymentSystem> pay(PaymentMethod method) {

        switch (method) {

            case PaymentMethod::UPI:
                return make_unique<UPIPayment>();

            case PaymentMethod::CARD:
                return make_unique<CardPayment>();

            case PaymentMethod::NET_BANKING:
                return make_unique<NetBanking>();
        }

        return nullptr;
    }
};



class PaymentHistory {
private:
    vector<PaymentDetails> history;

public:

    void appendHistory(const PaymentDetails& details) {
        history.push_back(details);
    }

    void displayHistory() const {

        cout << "\nPAYMENT HISTORY\n";

        if (history.empty()) {
            cout << "No transactions found.\n";
            return;
        }

        for (const auto& payment : history) {

            cout << "\nTransaction ID: "
                 << payment.getTransactionId();

            cout << "\nAmount: Rs. "
                 << payment.getAmount();

            cout << "\nPayment Method: "
                 << getMethodName(payment.getMethod());

            cout << "\nPayment Status: "
                 << getStatusName(payment.getStatus());
        }
    }
};



class PaymentController {
private:
    PaymentStratFactory factory;
    PaymentHistory history;

public:

    PaymentStatus processPayment(
        int amount,
        PaymentMethod method
    ) {

        if (amount <= 0) {
            cout << "Invalid payment amount!\n";
            return PaymentStatus::FAILED;
        }

        
        PaymentDetails details(amount, method);

        cout << "\nTransaction ID: "
             << details.getTransactionId() << "\n";

        unique_ptr<PaymentSystem> processor =
            factory.pay(method);

        if (!processor) {
            details.setStatus(PaymentStatus::FAILED);
            history.appendHistory(details);
            return PaymentStatus::FAILED;
        }

        
        PaymentStatus result =
            processor->processPayment(details);

        
        details.setStatus(result);

        
        history.appendHistory(details);

        
        cout << "\nFinal Payment Status: "
             << getStatusName(result) << "\n";

        return result;
    }

    void displayPaymentHistory() const {
        history.displayHistory();
    }
};



class User {
private:
    int userId;
    string userName;

    // Association with PaymentController
    PaymentController& payControl;

public:

    User(int id, string name, PaymentController& controller)
        : userId(id),
          userName(name),
          payControl(controller) {}

    void initiatePayment(int amount, PaymentMethod method) {

        cout << "\nUser: " << userName << "\n";

        payControl.processPayment(amount, method);
    }
};



int main() {

    PaymentController controller;

    User user(101, "Sarah", controller);

    // Demonstrating UPI payment
    cout << "\n========== UPI PAYMENT ==========\n";
    user.initiatePayment(500, PaymentMethod::UPI);

    // Demonstrating Card payment
    cout << "\n========== CARD PAYMENT ==========\n";
    user.initiatePayment(1000, PaymentMethod::CARD);

    // Demonstrating Net Banking payment
    cout << "\n========== NET BANKING PAYMENT ==========\n";
    user.initiatePayment(2000, PaymentMethod::NET_BANKING);

    // Display all transactions
    controller.displayPaymentHistory();

    return 0;
}