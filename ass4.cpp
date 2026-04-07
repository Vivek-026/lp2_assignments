#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Convert string to lowercase
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

int main() {
    string input;

    cout << "🤖 Customer Support Chatbot\n";
    cout << "Type 'exit' to end conversation\n\n";

    while (true) {
        cout << "You: ";
        getline(cin, input);

        input = toLower(input);

        if (input == "exit") {
            cout << "Bot: Thank you for visiting! Have a nice day 😊\n";
            break;
        }

        // Greeting
        else if (input.find("hello") != string::npos || input.find("hi") != string::npos) {
            cout << "Bot: Hello! How can I assist you today?\n";
        }

        // Order status
        else if (input.find("order") != string::npos && input.find("status") != string::npos) {
            cout << "Bot: Please enter your Order ID to check status.\n";
        }

        // Refund
        else if (input.find("refund") != string::npos) {
            cout << "Bot: Refunds are processed within 5-7 business days.\n";
        }

        // Complaint
        else if (input.find("complaint") != string::npos || input.find("problem") != string::npos) {
            cout << "Bot: We are sorry for the inconvenience. Please describe your issue.\n";
        }

        // Payment
        else if (input.find("payment") != string::npos) {
            cout << "Bot: We accept UPI, Credit/Debit Cards, and Net Banking.\n";
        }

        // Default response
        else {
            cout << "Bot: Sorry, I didn't understand that. Can you rephrase?\n";
        }
    }

    return 0;
}