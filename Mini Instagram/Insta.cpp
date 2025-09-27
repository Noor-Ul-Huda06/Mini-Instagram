#include <iostream>
#include <string>
#include <fstream>
#include <cstdio>
#include <ctime>

using namespace std;

// time
string getCurrentTimestamp()
{
    time_t now = time(0);
    char dt[26];
    ctime_s(dt, sizeof(dt), &now);
    return string(dt);
}

// Signup functionality (Account creation)
class Signup
{
public:
    string email_address;
    string phone;
    string user_name;
    string password;
    string gender;
    string city;
    int age;
    ofstream fout_login;
    ofstream fout_name;
    ofstream fout_message;
    bool ok;
    string st1, st2, st3, st4;
    Signup()
    {
        email_address = " ";
        phone = " ";
        user_name = " ";
        password = " ";
        gender = " ";
        city = " ";
        st1 = "male";
        st2 = "Male";
        st3 = "female";
        st4 = "Female";
        age = 0;
        ok = false;

    }
    void signup()
    {
        fout_login.open("login.txt", ios::app);

        // username
        cout << endl;
        do
        {
            ok = true;

            cout << "User_name (unique) : ";
            cin.ignore();
            getline(cin, user_name);
            for (int i = 0; i < user_name.length(); ++i)
            {
                if (user_name[i] == ' ')
                {
                    cout << "User Name should be without space " << endl;
                    ok = false;
                }
            }
            if (ok && !is_unique_username(user_name))
            {
                cout << "User Name already exists. Please choose a different name." << endl;
                ok = false;
            }
        } while (!ok);
        fout_name.open("name.txt", ios::app);
        fout_name << user_name << endl;
        fout_name.close();
        cout << endl;

        fout_message.open("message.txt", ios::app);
        fout_message << "->" << user_name << endl;
        fout_message.close();
        cout << endl;
        // password
        do
        {
            ok = true;
            cout << "Password : ";
            //cin.ignore();
            getline(cin, password);
            for (int i = 0; i < password.length(); ++i)
            {
                if (password[i] == ' ')
                {
                    cout << "Password should be without space " << endl;
                    ok = false;
                }
            }
        } while (!ok);

        cout << endl;
        // age
        cout << "Age : ";
        cin >> age;
        if (age < 15)
        {
            cout << "You are Underage, cannot create account ";
            exit(0);
        }

        cout << endl;
        // email address
        do
        {
            ok = true;
            cout << "Gmail Address : ";
            cin.ignore();
            getline(cin, email_address);
            for (int i = 0; i < email_address.length(); ++i)
            {
                if (email_address[i] == ' ')
                {
                    cout << "Invalid Email should not contain spaces " << endl;
                    ok = false;
                    break;
                }
            }
            if (ok)
            {
                if (email_address.length() >= 10 && email_address.substr(email_address.length() - 10) == "@gmail.com")
                {
                    ok = true;
                }
                else
                {
                    cout << "Invalid Email must end with '@gmail.com'.\n";
                    ok = false;
                }
            }
        } while (!ok);

        cout << endl;
        // gender
        do
        {
            ok = true;
            cout << "Gender (Male / Female) : ";
            getline(cin, gender);
            if (gender != st1 && gender != st2 && gender != st3 && gender != st4)
            {
                cout << "Invalid Input. Please enter 'Male' or 'Female': ";
                ok = false;
            }
        } while (!ok);

        cout << endl;
        // phone number
        do
        {
            ok = true;
            cout << "Phone Number : ";
            getline(cin, phone);
            if (phone.length() != 11)
            {
                cout << "Phone Number should contain 11 characters " << endl;
                ok = false;
            }
            for (int i = 0; i < phone.length(); ++i)
            {
                if (!isdigit(phone[i]))
                {
                    cout << "Phone Number should contain only digits " << endl;
                    ok = false;
                    break;
                }
            }
        } while (!ok);

        cout << endl;
        // city
        cout << "City : ";
        getline(cin, city);
        cout << endl;

        fout_login << user_name << endl;
        fout_login << password << endl;
        fout_login << age << endl;
        fout_login << email_address << endl;
        fout_login << gender << endl;
        fout_login << phone << endl;
        fout_login << city << endl;

        system("cls");
        cout << " \n\n\n\t\t\t" << user_name << " your INSTAGRAM account has been created successfully " << endl;
        system("cls");

        fout_login.close();
    }
    bool is_unique_username(const string& user_name)
    {
        ifstream fin_login("login.txt");
        string line;

        while (getline(fin_login, line))
        {
            if (line == user_name)
            {

                fin_login.close();
                return false;
            }
            for (int i = 0; i < 5; ++i)
            {
                getline(fin_login, line);
            }
        }

        fin_login.close();
        return true;
    }

};

class NotificationQueue {
private:
    struct NotificationNode {
        string message;
        NotificationNode* next;

        NotificationNode(const string& msg) : message(msg), next(nullptr) {}
    };

    NotificationNode* front;
    NotificationNode* rear;

public:
    NotificationQueue() : front(nullptr), rear(nullptr) {}

    // Add a notification to the queue
    void addNotification(const string& msg) {
        NotificationNode* newNode = new NotificationNode(msg);
        if (rear == nullptr) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Show all notifications
    void showAllNotifications() {
        if (front == nullptr) {
            cout << "No new notifications.\n";
            return;
        }

        NotificationNode* temp = front;
        cout << "Notifications:\n";
        while (temp != nullptr) {
            cout << "- " << temp->message << endl;
            temp = temp->next;
        }
    }

    // Remove the oldest notification
    void viewNotification() {
        if (front == nullptr) {
            cout << "No new notifications.\n";
            return;
        }

        NotificationNode* temp = front;
        cout << "Notification: " << temp->message << endl;

        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
    }

    bool isEmpty() const {
        return front == nullptr;
    }
};


// post

class post_Node
{
public:
    string post;
    post_Node* next;
    string timestamp;

    post_Node()
    {
        cout << "Share Your Post: ";
        cin.ignore();
        cin.clear();
        getline(cin, post);

        timestamp = getCurrentTimestamp();
        next = NULL;
    }
};
class post_stack
{
public:
    post_Node* top;
    post_stack()
    {
        top = NULL;
    }
    void push()
    {
        if (top == NULL)
        {
            top = new post_Node();
            return;
        }
        post_Node* temp = top;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp = new post_Node();
        top = temp;

    }
    void pop(const string& username)
    {
        if (top == NULL)
        {
            cout << "No posts from " << username << endl;
            return;
        }

        ofstream fout("post.txt", ios::app);
        if (!fout)
        {
            cout << "Error: Could not write to post.txt\n";
            return;
        }

        fout << "Username: " << username << endl;
        fout << "Post: " << top->post << endl;
        fout << "Date and Time: " << top->timestamp << endl;
        fout << "---END---" << endl;
        fout.close();

        post_Node* temp = top;
        top = top->next;
        delete temp;
    }

    void show_post(const string& username)
    {
        ifstream fin_post("post.txt");
        if (!fin_post)
        {
            cout << "Error: Could not open post.txt\n";
            return;
        }
        string line;
        bool userFound = false;
        while (getline(fin_post, line))
        {
            if (line == "Username: " + username)
            {
                userFound = true;
                cout << line << endl;
                while (getline(fin_post, line) && line != "---END---")
                {
                    cout << line << endl;
                }
            }
        }

        if (!userFound)
        {
            cout << "No posts found for " << username << endl;
        }

        fin_post.close();
    }


};


void displayPostsForUserAndFriends(const string& username) {
    ifstream graphFile("graph.txt");
    if (!graphFile) {
        cout << "Error: Could not open graph.txt\n";
        return;
    }

    string line;
    post_stack userPosts;

    while (getline(graphFile, line)) {
        size_t pos = line.find("->");
        if (pos == string::npos) continue;

        string user1 = line.substr(0, pos - 1);
        string user2 = line.substr(pos + 3);

        if (user1 == username) {
            cout << "Displaying posts for friend: " << user2 << endl;
            userPosts.show_post(user2);
        }

    }

    graphFile.close();
}

class message_node
{
public:
    string message;
    string to;
    string timestamp;
    message_node* next;

    message_node()
    {
        getMessage();
        getRecipient();
        setTimestamp();
        next = NULL;
    }

private:
    void getMessage()
    {
        cout << "Message: ";
        cin.ignore();
        getline(cin, message);
    }

    void getRecipient()
    {
        while (true)
        {
            cout << "To: ";
            getline(cin, to);

            if (isValidRecipient(to))
                break;

            cout << "User does not exist. Please try again." << endl;
        }
    }

    bool isValidRecipient(const string& recipient)
    {
        ifstream fin("name.txt");
        string line;

        while (fin >> line)
        {
            if (line == recipient)
                return true;
        }

        return false;
    }

    void setTimestamp()
    {
        time_t now;
        char dt[26];
        now = time(0);
        if (ctime_s(dt, sizeof(dt), &now) != 0)
        {
            cerr << "Error converting time to string." << endl;
            dt[0] = '\0';
        }
        timestamp = string(dt);
    }
};

class message_stack
{
    NotificationQueue notifications;
public:
    message_node* top;

    message_stack()
    {
        top = NULL;
    }

    void push()
    {
        message_node* new_node = new message_node();

        if (top == NULL)
        {
            top = new_node;
        }
        else
        {
            new_node->next = top;
            top = new_node;
        }
    }


    void pop(const string& username)
    {
        if (top == NULL)
        {
            cout << "No message" << endl;
            return;
        }

        ofstream fout("message.txt", ios::app);
        if (!fout.is_open())
        {
            cout << "Failed to open message file" << endl;
            return;
        }

        fout << "To: " << top->to << endl;
        fout << "From: " << username << endl;
        fout << "Message: " << top->message << endl;
        fout << "Date and Time: " << top->timestamp << endl;
        fout << "----------------------" << endl;
        fout.close();

        message_node* temp = top;
        top = top->next;
        delete temp;
    }

    void show_message(const string& username)
    {
        ifstream fin_message("message.txt");
        string line;
        bool userFound = false;
        while (getline(fin_message, line))
        {
            if (line == "To: " + username)
            {
                userFound = true;
                cout << line << endl;
                while (getline(fin_message, line) && line != "----------------------")
                {
                    cout << line << endl;
                }
            }
        }

        if (!userFound)
        {
            cout << "No Message found for " << username << endl;
        }

        fin_message.close();
    }

    void showNotifications() {
        notifications.showAllNotifications();
    }
};


class FollowRequest {
private:
    NotificationQueue notifications;
    struct Request {
        string sender;
        string receiver;
        string status;
    };

    void updateFile(const string& filename, const string& sender, const string& receiver, const string& status) {
        ofstream file(filename, ios::app);
        if (!file.is_open()) {
            cout << "Error: Unable to open file." << endl;
            return;
        }
        file << sender << "," << receiver << "," << status << endl;
        file.close();
    }

    bool updateRequestStatus(const string& filename, const string& sender, const string& receiver, const string& newStatus) {
        ifstream file(filename);
        ofstream tempFile("temp_friends.txt");

        if (!file.is_open() || !tempFile.is_open()) {
            cout << "Error: Unable to open file." << endl;
            return false;
        }

        bool requestFound = false;
        string line;
        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.rfind(',');

            if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) {
                tempFile << line << "\n";
                continue;
            }

            string senderInFile = line.substr(0, pos1);
            string receiverInFile = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string statusInFile = line.substr(pos2 + 1);

            if (senderInFile == sender && receiverInFile == receiver && statusInFile == "pending") {
                tempFile << senderInFile << "," << receiverInFile << "," << newStatus << endl;
                requestFound = true;
            }
            else {
                tempFile << line << "\n";
            }
        }

        file.close();
        tempFile.close();

        remove(filename.c_str());
        rename("temp_friends.txt", filename.c_str());

        return requestFound;
    }

public:
    void sendRequest(const string& sender, const string& receiver) {
        if (!Search(receiver)) {
            cout << "Error: Receiver does not exist.\n";
            return;
        }

        ofstream file("friends.txt", ios::app);
        if (file.is_open()) {
            file << sender << "," << receiver << ",pending request\n";
            file.close();
            cout << "Friend request sent to " << receiver << ".\n";
        }
        else {
            cout << "Error: Unable to open 'friends.txt' for writing.\n";
        }
    }

    void acceptRequest(const string& receiver, const string& sender) {
        ifstream file("friends.txt");
        if (!file.is_open()) {
            cout << "Error: Unable to open 'friends.txt' for reading.\n";
            return;
        }

        ofstream tempFile("temp_friends.txt");
        if (!tempFile.is_open()) {
            cout << "Error: Unable to open 'temp_friends.txt' for writing.\n";
            file.close();
            return;
        }

        bool requestFound = false;
        string line;

        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.rfind(',');

            if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) {
                tempFile << line << "\n";
                continue;
            }

            string senderName = line.substr(0, pos1);
            string receiverName = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string status = line.substr(pos2 + 1);

            if (receiverName == receiver && senderName == sender && status == "pending request") {
                tempFile << senderName << "," << receiverName << ",accepted\n";
                requestFound = true;
            }
            else {
                tempFile << line << "\n";
            }
        }

        file.close();
        tempFile.close();

        remove("friends.txt");
        rename("temp_friends.txt", "friends.txt");

        if (requestFound) {
            cout << "Friend request from '" << sender << "' accepted successfully.\n";
            createGraphFromRequests();
        }
        else {
            cout << "No pending friend request from '" << sender << "' found.\n";
        }
    }

    bool Search(const string& friendName) {
        ifstream file("login.txt");
        string line;
        while (getline(file, line)) {
            if (line == friendName) {
                return true;
            }
        }
        return false;
    }


    void showPendingRequests(const string& currentUser) {
        ifstream file("friends.txt");
        if (!file.is_open()) {
            cout << "Error: Unable to open 'friends.txt' for reading.\n";
            return;
        }

        string line;
        bool foundRequest = false;

        cout << "\nPending requests for " << currentUser << ":\n";

        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.rfind(',');

            if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) {
                continue;
            }

            string sender = line.substr(0, pos1);
            string receiver = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string status = line.substr(pos2 + 1);

            if (receiver == currentUser && status == "pending request") {
                cout << "Request from: " << sender << " Status: " << status << endl;
                foundRequest = true;
            }
        }

        if (!foundRequest) {
            cout << "No pending requests.\n";
        }

        file.close();
    }

    void createGraphFromRequests() {
        ifstream friendsFile("friends.txt");
        ofstream graphFile("graph.txt");

        if (!friendsFile.is_open()) {
            cout << "Error: Unable to open 'friends.txt'.\n";
            return;
        }

        if (!graphFile.is_open()) {
            cout << "Error: Unable to open 'graph.txt'.\n";
            friendsFile.close();
            return;
        }

        string line;

        while (getline(friendsFile, line)) {
            int pos1 = -1, pos2 = -1;

            for (int i = 0; i < line.length(); i++) {
                if (line[i] == ',') {
                    pos1 = i;
                    break;
                }
            }

            for (int i = line.length() - 1; i >= 0; i--) {
                if (line[i] == ',') {
                    pos2 = i;
                    break;
                }
            }

            if (pos1 == -1 || pos2 == -1 || pos1 == pos2) {
                continue;
            }
            string user = line.substr(0, pos1);
            string friendName = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string status = line.substr(pos2 + 1);

            if (status == "accepted") {
                graphFile << user << " -> " << friendName << "\n";
                graphFile << friendName << " -> " << user << "\n";
            }
        }

        friendsFile.close();
        graphFile.close();
        cout << "Graph edges saved to 'graph.txt'.\n";
    }