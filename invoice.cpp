
#include "invoice.h"

#include "Subscriber.h"
#include "CDR.h"
#include "UsageMeter.h"

#include <iomanip>

// ==========================================
// TaxBreakdown IMPLEMENTATION
// ==========================================

TaxBreakdown::TaxBreakdown()
    : taxRate(15.0), taxAmount(0.0) {}

void TaxBreakdown::calculate(double taxableAmount) {
    taxAmount = taxableAmount * taxRate / 100.0;
}

double TaxBreakdown::getTaxAmount() const {
    return taxAmount;
}

double TaxBreakdown::getTaxRate() const {
    return taxRate;
}

// ==========================================
// BillableDocument IMPLEMENTATION
// ==========================================

BillableDocument::BillableDocument()
    : subtotal(0.0), discount(0.0), total(0.0) {}

// ==========================================
// INVOICE CONSTRUCTOR
// ==========================================

Invoice::Invoice(string name, string phone,
                 int calls, int data, int sms)
    : customerName(name),
      phoneNumber(phone),
      callMinutes(calls),
      dataMB(data),
      smsCount(sms),
      subscriber(nullptr),
      usageMeter(nullptr),
      overageRate(0.25) {

    subtotal = 0.0;
    discount = 0.0;
    total = 0.0;
}

// ==========================================
// DESTRUCTOR
// ==========================================

Invoice::~Invoice() {
    // Subscriber, UsageRecord and UsageMeter objects
    // are externally owned. Invoice does not delete them.

    cout << "Invoice object destroyed." << endl;
}

// ==========================================
// ORIGINAL BILLING CALCULATIONS
// ==========================================

// Step 1: Calculate subtotal.
void Invoice::calculateSubtotal() {

    // Original manual billing calculations.
    double callCharges = callMinutes * 3.0;
    double dataCharges = dataMB * 0.25;
    double smsCharges = smsCount * 0.5;

    subtotal = callCharges + dataCharges + smsCharges;

    // Add charges from attached CDR records.
    subtotal += calculateCDRCharges();

    // Add UsageMeter overage charges if attached.
    if (usageMeter != nullptr) {
        subtotal += usageMeter->calculateOverageCharges(overageRate);
    }
}

// Step 2: Apply 10% discount.
void Invoice::applyDiscount() {
    discount = subtotal * 10.0 / 100.0;
}

// Step 3: Calculate 15% GST.
void Invoice::calculateTax() {
    double taxableAmount = subtotal - discount;

    if (taxableAmount < 0.0) {
        taxableAmount = 0.0;
    }

    taxDetails.calculate(taxableAmount);
}

// Step 4: Calculate final total.
void Invoice::calculateTotal() {

    total = subtotal - discount
          + taxDetails.getTaxAmount();
}

// ==========================================
// ASSOCIATION WITH SUBSCRIBER
// ==========================================

void Invoice::attachSubscriber(Subscriber* subscriberRef) {

    subscriber = subscriberRef;

    if (subscriber != nullptr) {
        customerName = subscriber->getName();
        phoneNumber = subscriber->getPhoneNumber();
    }
}

// ==========================================
// AGGREGATION WITH CDR MODULE
// ==========================================

void Invoice::addUsageRecord(UsageRecord* record) {

    if (record == nullptr) {
        cout << "Cannot attach an empty CDR record." << endl;
        return;
    }

    usageRecords.push_back(record);

    cout << "CDR record " << record->getRecordID()
         << " attached to invoice." << endl;
}

void Invoice::clearUsageRecords() {

    // Only remove references.
    // Do not delete externally owned records.

    usageRecords.clear();

    cout << "Invoice CDR records cleared." << endl;
}

double Invoice::calculateCDRCharges() {

    double cdrTotal = 0.0;

    for (UsageRecord* record : usageRecords) {

        if (record != nullptr) {

            double cost = record->calculateCost();

            cdrTotal += cost;
        }
    }

    return cdrTotal;
}

// ==========================================
// ASSOCIATION WITH USAGEMETER
// ==========================================

void Invoice::attachUsageMeter(UsageMeter* meter) {

    usageMeter = meter;

    cout << "UsageMeter attached to invoice." << endl;
}

void Invoice::calculateOverageCharge(double ratePerMB) {

    if (ratePerMB <= 0.0) {
        cout << "Invalid overage rate." << endl;
        return;
    }

    overageRate = ratePerMB;

    if (usageMeter != nullptr) {

        cout << "Overage charges: Rs. "
             << usageMeter->calculateOverageCharges(overageRate)
             << endl;
    }
}

// ==========================================
// PRINT INVOICE
// ==========================================

void Invoice::printInvoice() {

    cout << fixed << setprecision(2);

    cout << "\n========================================" << endl;
    cout << "           TELECOM BILLING INVOICE      " << endl;
    cout << "========================================" << endl;

    cout << "Customer       : " << customerName << endl;
    cout << "Phone Number   : " << phoneNumber << endl;

    if (subscriber != nullptr) {
        cout << "Subscriber     : " << subscriber->getName() << endl;
    }

    cout << "----------------------------------------" << endl;

    cout << "Manual Usage Charges" << endl;

    cout << "Calls          : " << callMinutes
         << " minutes = Rs. " << callMinutes * 3.0 << endl;

    cout << "Data           : " << dataMB
         << " MB = Rs. " << dataMB * 0.25 << endl;

    cout << "SMS            : " << smsCount
         << " = Rs. " << smsCount * 0.5 << endl;

    cout << "----------------------------------------" << endl;

    cout << "Attached CDR Records: "
         << usageRecords.size() << endl;

    for (UsageRecord* record : usageRecords) {

        if (record != nullptr) {

            cout << "CDR ID: " << record->getRecordID()
                 << " | Cost: Rs. "
                 << record->calculateCost() << endl;
        }
    }

    if (usageMeter != nullptr) {

        cout << "Data Overage    : "
             << usageMeter->getOverageMB()
             << " MB" << endl;
    }

    cout << "----------------------------------------" << endl;

    cout << "Subtotal        : Rs. " << subtotal << endl;
    cout << "Discount (10%)  : Rs. " << discount << endl;

    cout << "GST ("
         << taxDetails.getTaxRate()
         << "%)          : Rs. "
         << taxDetails.getTaxAmount() << endl;

    cout << "----------------------------------------" << endl;

    cout << "FINAL TOTAL     : Rs. " << total << endl;

    cout << "========================================" << endl;
}

// ==========================================
// GETTERS
// ==========================================

double Invoice::getSubtotal() const {
    return subtotal;
}

double Invoice::getDiscount() const {
    return discount;
}

double Invoice::getTax() const {
    return taxDetails.getTaxAmount();
}

double Invoice::getTotal() const {
    return total;
}
