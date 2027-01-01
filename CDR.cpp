
#include "CDR.h"
#include <iostream>
using namespace std;

// ================= UsageRecord =================

UsageRecord::UsageRecord(string number, string id) {
    subscriberNumber = number;
    recordID = id;
}

string UsageRecord::getSubscriberNumber() {
    return subscriberNumber;
}

string UsageRecord::getRecordID() {
    return recordID;
}

void UsageRecord::displayBasicInfo() {
    cout << "Subscriber Number: " << subscriberNumber << endl;
    cout << "Record ID: " << recordID << endl;
}

UsageRecord::~UsageRecord() {
}

// ================= VoiceCall =================

VoiceCall::VoiceCall(string number, string id, int time, double rate)
    : UsageRecord(number, id) {
    duration = time;
    ratePerMinute = rate;
}

double VoiceCall::calculateCost() {
    return (duration / 60.0) * ratePerMinute;
}

void VoiceCall::displayCall() {
    cout << "\n----- Voice Call Details -----" << endl;
    displayBasicInfo();
    cout << "Call Duration: " << duration << " seconds" << endl;
    cout << "Rate Per Minute: $" << ratePerMinute << endl;
    cout << "Total Call Cost: $" << calculateCost() << endl;
}

// ================= SMSRecord =================

SMSRecord::SMSRecord(string number, string id, int count, double rate)
    : UsageRecord(number, id) {
    messageCount = count;
    ratePerSMS = rate;
}

double SMSRecord::calculateCost() {
    return messageCount * ratePerSMS;
}

void SMSRecord::displaySMS() {
    cout << "\n----- SMS Record Details -----" << endl;
    displayBasicInfo();
    cout << "Number of Messages: " << messageCount << endl;
    cout << "Rate Per SMS: $" << ratePerSMS << endl;
    cout << "Total SMS Cost: $" << calculateCost() << endl;
}

// ================= DataUsage =================

DataUsage::DataUsage(string number, string id, double data, double rate)
    : UsageRecord(number, id) {
    dataUsedMB = data;
    ratePerMB = rate;
}

double DataUsage::calculateCost() {
    return dataUsedMB * ratePerMB;
}

void DataUsage::displayDataUsage() {
    cout << "\n----- Data Usage Details -----" << endl;
    displayBasicInfo();
    cout << "Data Used: " << dataUsedMB << " MB" << endl;
    cout << "Rate Per MB: $" << ratePerMB << endl;
    cout << "Total Data Cost: $" << calculateCost() << endl;
}

// ================= CDRCollection =================

// Adds an existing CDR record to the collection.
// The collection does not own or delete the record.
bool CDRCollection::addRecord(UsageRecord* record) {
    if (record == nullptr) {
        cout << "Cannot add an empty CDR record." << endl;
        return false;
    }

    records.push_back(record);

    cout << "CDR record " << record->getRecordID()
         << " added to collection." << endl;

    return true;
}

// Returns the number of stored CDR pointers.
int CDRCollection::getRecordCount() const {
    return static_cast<int>(records.size());
}

// Calculates the combined cost of all records.
double CDRCollection::calculateTotalCost() const {
    double total = 0.0;

    for (UsageRecord* record : records) {
        if (record != nullptr) {
            total += record->calculateCost();
        }
    }

    return total;
}

// Displays all stored CDR records.
void CDRCollection::displayRecords() const {
    if (records.empty()) {
        cout << "No CDR records available." << endl;
        return;
    }

    cout << "\n========== CDR COLLECTION ==========" << endl;

    for (UsageRecord* record : records) {
        if (record != nullptr) {
            record->displayBasicInfo();

            cout << "Record Cost: $"
                 << record->calculateCost() << endl;

            cout << "-----------------------------------" << endl;
        }
    }

    cout << "Total Records: " << getRecordCount() << endl;

    cout << "Combined Cost: $"
         << calculateTotalCost() << endl;

    cout << "===================================" << endl;
}
