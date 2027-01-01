
#ifndef INVOICE_H
#define INVOICE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Forward declarations prevent circular header dependencies.
class Subscriber;
class UsageRecord;
class UsageMeter;

// ==========================================
// COMPOSITION: TaxBreakdown
// ==========================================
class TaxBreakdown {
private:
    double taxRate;
    double taxAmount;

public:
    TaxBreakdown();

    void calculate(double taxableAmount);
    double getTaxAmount() const;
    double getTaxRate() const;
};

// ==========================================
// INHERITANCE: BillableDocument
// ==========================================
class BillableDocument {
protected:
    double subtotal;
    double discount;
    double total;

public:
    BillableDocument();

    virtual void calculateSubtotal() = 0;
    virtual void calculateTotal() = 0;

    virtual ~BillableDocument() {}
};

// ==========================================
// INVOICE CLASS
// ==========================================
class Invoice : public BillableDocument {
private:
    string customerName;
    string phoneNumber;

    int callMinutes;
    int dataMB;
    int smsCount;

    // Composition: Invoice owns its TaxBreakdown.
    TaxBreakdown taxDetails;

    // Association: references an externally owned Subscriber.
    Subscriber* subscriber;

    // Aggregation: references externally owned CDR records.
    vector<UsageRecord*> usageRecords;

    // Optional association with Module 3.
    UsageMeter* usageMeter;

    double overageRate;

public:

    // Original constructor: preserved for main.cpp compatibility.
    Invoice(string name, string phone, int calls, int data, int sms);

    ~Invoice() override;

    // Existing public methods: signatures preserved.
    void calculateSubtotal() override;
    void applyDiscount();
    void calculateTax();
    void calculateTotal() override;
    void printInvoice();

    // Association with Module 1.
    void attachSubscriber(Subscriber* subscriberRef);

    // Aggregation with Module 2.
    void addUsageRecord(UsageRecord* record);
    void clearUsageRecords();
    double calculateCDRCharges();

    // Association with Module 3.
    void attachUsageMeter(UsageMeter* meter);
    void calculateOverageCharge(double ratePerMB);

    // Additional getters.
    double getSubtotal() const;
    double getDiscount() const;
    double getTax() const;
    double getTotal() const;

};

#endif
