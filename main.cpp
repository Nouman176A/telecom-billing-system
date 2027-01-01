#include <iostream>
#include <limits>
#include "Subscriber.h"
#include "CDR.h"
#include "invoice.h"
using namespace std;

namespace {
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printCdrDetails(UsageRecord* record) {
    if (!record) {
        cout << "No CDR record attached." << endl;
        return;
    }
    if (VoiceCall* call = dynamic_cast<VoiceCall*>(record)) {
        call->displayCall();
    } else if (SMSRecord* sms = dynamic_cast<SMSRecord*>(record)) {
        sms->displaySMS();
    } else if (DataUsage* data = dynamic_cast<DataUsage*>(record)) {
        data->displayDataUsage();
    } else {
        record->displayBasicInfo();
        cout << "Cost: $" << record->calculateCost() << endl;
    }
}
} // namespace

int main() {
    // Independent wallets (Aggregation)
    Wallet wallet1(500.0);
    Wallet wallet2(120.0);

    // Polymorphic accounts (Inheritance)
    PrepaidAccount acc1("ACC-PRE-101", true);
    PostpaidAccount acc2("ACC-POST-202", 300.0, true);

    Subscriber subscribers[2] = {
        Subscriber("310260991820", "0300-1234567", "Ayesha", true, &wallet1, &acc1),
        Subscriber("310260991821", "0321-7654321", "Bilal", false, &wallet2, &acc2)
    };

    // Sample CDR objects from Module 2 (Association)
    VoiceCall callRecord("0300-1234567", "CDR-CALL-01", 180, 3.0);
    SMSRecord smsRecord("0300-1234567", "CDR-SMS-02", 25, 0.5);
    DataUsage dataRecord("0321-7654321", "CDR-DATA-03", 150.0, 0.25);

    // Sample Invoice objects from Module 4 (Association)
    Invoice invoice1("Ayesha", "0300-1234567", 15, 400, 30);
    Invoice invoice2("Bilal", "0321-7654321", 8, 120, 10);
    Invoice* invoices[2] = { &invoice1, &invoice2 };

    int choice = -1;
    while (true) {
        cout << "\n================ TELECOM BILLING MENU ================" << endl;
        cout << "1. Display Subscriber Profile" << endl;
        cout << "2. Verify / Update KYC" << endl;
        cout << "3. Top-Up Wallet" << endl;
        cout << "4. Apply Manual Usage Charge" << endl;
        cout << "5. Request Emergency Loan" << endl;
        cout << "6. Attach & Inspect CDR Record (Module 2)" << endl;
        cout << "7. Charge Subscriber from Attached CDR" << endl;
        cout << "8. Attach, Calculate & Print Invoice (Module 4)" << endl;
        cout << "9. Swap Shared Wallet (Aggregation Demo)" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Enter a number." << endl;
            clearInput();
            continue;
        }

        if (choice == 0) {
            cout << "Exiting system..." << endl;
            break;
        }

        int subIndex = 0;
        cout << "Select subscriber (0 = Ayesha, 1 = Bilal): ";
        if (!(cin >> subIndex) || subIndex < 0 || subIndex > 1) {
            cout << "Invalid subscriber selection." << endl;
            clearInput();
            continue;
        }

        Subscriber& currentSub = subscribers[subIndex];

        switch (choice) {
            case 1:
                currentSub.displayProfile();
                break;

            case 2: {
                int kycChoice = 0;
                cout << "KYC status (1 = Verified, 0 = Unverified): ";
                if (!(cin >> kycChoice)) {
                    clearInput();
                    cout << "Invalid KYC input." << endl;
                    break;
                }
                currentSub.verifyKyc(kycChoice == 1);
                break;
            }

            case 3: {
                double amount = 0.0;
                cout << "Enter top-up amount: ";
                if (!(cin >> amount)) {
                    clearInput();
                    cout << "Invalid amount." << endl;
                    break;
                }
                currentSub.topUp(amount);
                break;
            }

            case 4: {
                double amount = 0.0;
                cout << "Enter charge amount: ";
                if (!(cin >> amount)) {
                    clearInput();
                    cout << "Invalid amount." << endl;
                    break;
                }
                currentSub.chargeUsage(amount);
                break;
            }

            case 5: {
                double amount = 0.0;
                cout << "Enter emergency loan amount (1 - 10): ";
                if (!(cin >> amount)) {
                    clearInput();
                    cout << "Invalid amount." << endl;
                    break;
                }
                currentSub.requestEmergencyLoan(amount);
                break;
            }

            case 6: {
                int cdrType = 1;
                cout << "Choose CDR (1 = VoiceCall, 2 = SMSRecord, 3 = DataUsage): ";
                if (!(cin >> cdrType)) {
                    clearInput();
                    cout << "Invalid CDR option." << endl;
                    break;
                }
                UsageRecord* selected = &callRecord;
                if (cdrType == 2) selected = &smsRecord;
                else if (cdrType == 3) selected = &dataRecord;

                currentSub.attachUsageRecord(selected);
                printCdrDetails(selected);
                break;
            }

            case 7:
                currentSub.chargeFromAttachedUsage();
                break;

            case 8: {
                Invoice* inv = invoices[subIndex];
                currentSub.attachInvoice(inv);
                inv->calculateSubtotal();
                inv->applyDiscount();
                inv->calculateTax();
                inv->calculateTotal();
                inv->printInvoice();
                break;
            }

            case 9: {
                int walletChoice = 1;
                cout << "Attach wallet (1 = wallet1, 2 = wallet2): ";
                if (!(cin >> walletChoice)) {
                    clearInput();
                    cout << "Invalid wallet choice." << endl;
                    break;
                }
                currentSub.setWallet(walletChoice == 2 ? &wallet2 : &wallet1);
                cout << "Wallet updated for " << currentSub.getName() << "." << endl;
                break;
            }

            default:
                cout << "Invalid menu option." << endl;
                break;
        }
    }

    return 0;
}