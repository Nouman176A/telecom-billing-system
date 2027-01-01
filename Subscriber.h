#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include <string>
#include "CDR.h"
#include "invoice.h"
using namespace std;

class SimProfile {
private:
    string imsi;
    string phoneNumber;
    bool kycVerified;

public:
    SimProfile();
    SimProfile(string subImsi, string subPhone, bool kyc);

    string getImsi() const;
    string getPhoneNumber() const;
    bool isKycVerified() const;
    void verifyKyc(bool status);
};

class Wallet {
private:
    double balance;
    bool emergencyUsed;

public:
    Wallet();
    explicit Wallet(double startBalance);

    double getBalance() const;
    bool isEmergencyUsed() const;
    void topUp(double amount, bool kycDone);
    bool deduct(double amount, bool allowOverdraft, double creditLimit);
    void requestEmergencyBalance(double amount, bool kycDone);
};

class Account {
protected:
    string accountId;
    bool active;

public:
    Account(string id, bool isActive = true);
    virtual ~Account() {}

    string getAccountId() const;
    bool isActive() const;
    void setActive(bool status);

    virtual string getPlanName() const = 0;
    virtual bool applyCharge(Wallet* wallet, double amount) = 0;
};

class PrepaidAccount : public Account {
public:
    explicit PrepaidAccount(string id, bool isActive = true);
    string getPlanName() const override;
    bool applyCharge(Wallet* wallet, double amount) override;
};

class PostpaidAccount : public Account {
private:
    double creditLimit;

public:
    PostpaidAccount(string id, double limit = 50.0, bool isActive = true);
    string getPlanName() const override;
    bool applyCharge(Wallet* wallet, double amount) override;
};

class Subscriber {
private:
    string name;
    SimProfile sim;              // Composition
    Wallet* wallet;              // Aggregation
    Account* account;            // Inheritance / Polymorphism
    UsageRecord* latestUsage;    // Association with Module 2 (CDR)
    Invoice* latestInvoice;      // Association with Module 4 (Invoice)

public:
    Subscriber(string subImsi, string subPhone, string subName, bool kyc,
               Wallet* sharedWallet, Account* accountRef);

    string getName() const;
    string getPhoneNumber() const;

    void setWallet(Wallet* sharedWallet);
    void setAccount(Account* accountRef);
    void attachUsageRecord(UsageRecord* record);
    void attachInvoice(Invoice* invoice);

    void verifyKyc(bool status);
    void topUp(double amount);
    void chargeUsage(double amount);
    void chargeFromAttachedUsage();
    void requestEmergencyLoan(double amount);
    void displayProfile() const;
};

#endif