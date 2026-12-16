
#include <bits/stdc++.h>
using namespace std;

// Forward declarations
class Recipient;
class Notification;


// 1. Device class
class Device {
public:
    bool active = false;
    bool registered = false;
    bool loggedIn = false;
    bool notifsEnabled = false;

    int uniqueID = 0;
    string platform;
};


// 2. DeviceFiltering class
// Recipient is not fully defined yet.
// So we only DECLARE the method here.
class DeviceFiltering {
public:
    vector<Device*> filter(const Recipient& recipient);
};

class NotifStrategy {
public:
    virtual void sendNotification(Notification* notification) = 0;

    virtual ~NotifStrategy() = default;
};

class Recipient {
public:
    vector<Device*> devices;

    string name;
    int id = 0;
    long long phoneNum = 0;
    string email;

    const vector<Device*>& getDevice() const {
        return devices;
    }

    void setDevice(const vector<Device*>& devs) {
        devices = devs;
    }
};

class Notification {
public:
    int notificationID = 0;
    string notificationText;

    Recipient* recipient;
    NotifStrategy* notificationStrategy;

    // DeviceFiltering is a normal object, not a pointer.
    DeviceFiltering filterDev;

    Notification(Recipient& r, NotifStrategy& strategy)
        : recipient(&r),
          notificationStrategy(&strategy) {}

    void setNotificationText(const string& text) {
        notificationText = text;
    }

    string getNotificationText() const {
        return notificationText;
    }

    void sendNotification() {
        notificationStrategy->sendNotification(this);
    }
};


// 6. DeviceFiltering implementation
// Now Recipient has been fully defined.
// We can access its methods.
vector<Device*> DeviceFiltering::filter(const Recipient& recipient) {

    const vector<Device*>& allDevices = recipient.getDevice();

    vector<Device*> filteredDevice;

    for (auto d : allDevices) {

        if (d->active &&
            d->loggedIn &&
            d->notifsEnabled &&
            d->registered) {

            filteredDevice.push_back(d);
        }
    }

    return filteredDevice;
}

class SMSNotif : public NotifStrategy {
public:
    void sendNotification(Notification* notification) override {

        cout << "Sending SMS notification: "
             << notification->getNotificationText()
             << "\nTo phone number: "
             << notification->recipient->phoneNum
             << endl;
    }
};

class PushNotif : public NotifStrategy {
public:
    void sendNotification(Notification* notification) override {

        cout << "Sending Push notification: "
             << notification->getNotificationText()
             << endl;

        // Access DeviceFiltering object using .
        // Access Notification pointer using ->.
        vector<Device*> filteredDevices =
            notification->filterDev.filter(*notification->recipient);

        for (auto d : filteredDevices) {

            cout << "Device ID: " << d->uniqueID
                 << " Platform: " << d->platform
                 << endl;
        }
    }
};


class EmailNotif : public NotifStrategy {
public:
    void sendNotification(Notification* notification) override {

        cout << "Sending Email notification: "
             << notification->getNotificationText()
             << "\nTo email: "
             << notification->recipient->email
             << endl;
    }
};


int main() {

    Device d1;
    d1.uniqueID = 101;
    d1.platform = "Android";
    d1.active = true;
    d1.registered = true;
    d1.loggedIn = true;
    d1.notifsEnabled = true;

    Device d2;
    d2.uniqueID = 102;
    d2.platform = "iOS";
    d2.active = true;
    d2.registered = true;
    d2.loggedIn = false;
    d2.notifsEnabled = true;

    Recipient r;
    r.name = "Alex";
    r.id = 1;
    r.phoneNum = 9876543210LL;
    r.email = "alex@example.com";

    r.setDevice({&d1, &d2});

    PushNotif pushStrategy;
    SMSNotif smsStrategy;
    EmailNotif emailStrategy;

    Notification n(r, pushStrategy);

    n.setNotificationText("You have a new notification!");

    n.sendNotification();

    return 0;
}
