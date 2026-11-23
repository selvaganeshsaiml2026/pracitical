
#include <iostream>
#include <vector>
#include <memory>
#include <string>
using namespace std;

/**
 * Observer interface
 */
class Observer
{
public:
    virtual void notify(const string& message) = 0;
    virtual ~Observer() {}
};

/**
 * Email notification observer
 */
class EmailNotification : public Observer
{
private:
    string email;

public:
    EmailNotification(string e)
    {
        email = e;
    }

    void notify(const string& message) override
    {
        cout << "Email sent to " << email
             << ": " << message << endl;
    }
};

/**
 * SMS notification observer
 */
class SMSNotification : public Observer
{
private:
    string phoneNumber;

public:
    SMSNotification(string number)
    {
        phoneNumber = number;
    }

    void notify(const string& message) override
    {
        cout << "SMS sent to " << phoneNumber
             << ": " << message << endl;
    }
};

/**
 * Factory class for creating notifications
 */
class NotificationFactory
{
public:
    static shared_ptr<Observer> createNotification(
        const string& type,
        const string& receiver)
    {
        if (type == "EMAIL")
        {
            return make_shared<EmailNotification>(receiver);
        }
        else if (type == "SMS")
        {
            return make_shared<SMSNotification>(receiver);
        }

        return nullptr;
    }
};

/**
 * Singleton Event Manager
 */
class EventManager
{
private:
    vector<shared_ptr<Observer>> observers;

    // Private constructor
    EventManager()
    {
    }

public:
    // Delete copy constructor and assignment operator
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    // Singleton access method
    static EventManager& getInstance()
    {
        static EventManager instance;
        return instance;
    }

    void subscribe(shared_ptr<Observer> observer)
    {
        observers.push_back(observer);
    }

    void triggerEvent(const string& message)
    {
        cout << "\nEvent Triggered: "
             << message << endl;

        cout << "Sending Notifications...\n";

        for (auto observer : observers)
        {
            observer->notify(message);
        }
    }
};

int main()
{
    // Access Singleton EventManager
    EventManager& manager = EventManager::getInstance();

    int n;
    string type, receiver, message;

    cout << "Enter number of subscribers: ";
    cin >> n;

    // Get subscriber details
    for (int i = 0; i < n; i++)
    {
        cout << "\nSubscriber " << i + 1 << endl;

        cout << "Enter notification type (EMAIL/SMS): ";
        cin >> type;

        cout << "Enter receiver details: ";
        cin >> receiver;

        // Create observer using Factory Pattern
        shared_ptr<Observer> user =
            NotificationFactory::createNotification(
                type, receiver);

        if (user != nullptr)
        {
            manager.subscribe(user);
            cout << "Subscriber added successfully!" << endl;
        }
        else
        {
            cout << "Invalid notification type!" << endl;
        }
    }

    // Get event message
    cin.ignore();

    cout << "\nEnter event message: ";
    getline(cin, message);

    // Trigger event
    manager.triggerEvent(message);

    return 0;
}
