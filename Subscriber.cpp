#include "Subscriber.h"
#include <iostream>
using namespace std;

// ================= SimProfile =================
SimProfile::SimProfile() : imsi(""), phoneNumber(""), kycVerified(false) {}

SimProfile::SimProfile(string subImsi, string subPhone, bool kyc)
    : imsi(subImsi), phoneNumber(subPhone), kycVerified(kyc) {}

string SimProfile::getImsi() const { return imsi; }
string SimProfile::getPhoneNumber() const { return phoneNumber; }
bool SimProfile::isKycVerified() const { return kycVerified; }
void SimProfile::verifyKyc(bool status) { kycVerified = status; }

// ================= Wallet =================
Wallet::Wallet() : balance(0.0), emergencyUsed(false) {}

Wallet::Wallet(double startBalance)
    : balance(startBalance >= 0.0 ? startBalance : 0.0), emergencyUsed(false) {}

double Wallet::getBalance() const { return balance; }
bool Wallet::isEmergencyUsed() const { return emergencyUsed; }

void Wallet::topUp(double amount, bool kycDone) {
    if (!kycDone) {
        cout << "Top-up failed: KYC not verified." << endl;
        return;
    }
    if (amount <= 0.0) {
        cout << "Top-up failed: amount must be positive." << endl;
        return;
    }
    balance += amount;
    cout << "Top-up successful: +$" << amount << " (Balance: $" << balance << ")" << endl;
}

bool Wallet::deduct(double amount, bool allowOverdraft, double creditLimit) {
    if (amount <= 0.0) {
        cout << "Invalid charge amount." << endl;
        return false;
    }
    if (!allowOverdraft) {
        if (balance < amount) {
            cout << "Insufficient prepaid balance." << endl;
            return false;
        }
        balance -= amount;
        cout << "Deducted $" << amount << " (Balance: $" << balance << ")" << endl;
        return true;
    }
    // Postpaid allows balance down to -creditLimit
    if ((balance - amount) < -creditLimit) {
        cout << "Credit limit exceeded for postpaid account." << endl;
        return false;
    }
    balance -= amount;
    cout << "Postpaid charge recorded: $" << amount << " (Balance: $" << balance << ")" << endl;
    return true;
}

void Wallet::requestEmergencyBalance(double amount, bool kycDone) {
    if (!kycDone) {
        cout << "Emergency loan denied: KYC not verified." << endl;
        return;
    }
    if (emergencyUsed) {
        cout << "Emergency loan already used." << endl;
        return;
    }
    if (amount <= 0.0 || amount > 10.0) {
        cout << "Emergency loan must be between $1 and $10." << endl;
        return;
    }
    balance += amount;
    emergencyUsed = true;
    cout << "Emergency loan granted: +$" << amount << " (Balance: $" << balance << ")" << endl;
}

// ================= Account Hierarchy =================
Account::Account(string id, bool isActive) : accountId(id), active(isActive) {}
string Account::getAccountId() const { return accountId; }
bool Account::isActive() const { return active; }
void Account::setActive(bool status) { active = status; }

PrepaidAccount::PrepaidAccount(string id, bool isActive) : Account(id, isActive) {}
string PrepaidAccount::getPlanName() const { return "Prepaid"; }
bool PrepaidAccount::applyCharge(Wallet* wallet, double amount) {
    if (!active || wallet == nullptr) return false;
    return wallet->deduct(amount, false, 0.0);
}

PostpaidAccount::PostpaidAccount(string id, double limit, bool isActive)
    : Account(id, isActive), creditLimit(limit) {}
string PostpaidAccount::getPlanName() const { return "Postpaid"; }
bool PostpaidAccount::applyCharge(Wallet* wallet, double amount) {
    if (!active || wallet == nullptr) return false;
    return wallet->deduct(amount, true, creditLimit);
}

// ================= Subscriber =================
Subscriber::Subscriber(string subImsi, string subPhone, string subName, bool kyc,
                       Wallet* sharedWallet, Account* accountRef)
    : name(subName), sim(subImsi, subPhone, kyc), wallet(sharedWallet),
      account(accountRef), latestUsage(nullptr), latestInvoice(nullptr) {}

string Subscriber::getName() const { return name; }
string Subscriber::getPhoneNumber() const { return sim.getPhoneNumber(); }

void Subscriber::setWallet(Wallet* sharedWallet) { wallet = sharedWallet; }
void Subscriber::setAccount(Account* accountRef) { account = accountRef; }

void Subscriber::attachUsageRecord(UsageRecord* record) {
    latestUsage = record;
}

void Subscriber::attachInvoice(Invoice* invoice) {
    latestInvoice = invoice;
}

void Subscriber::verifyKyc(bool status) {
    sim.verifyKyc(status);
    cout << "[" << name << "] KYC set to " << (status ? "Verified" : "Unverified") << endl;
}

void Subscriber::topUp(double amount) {
    if (!wallet) {
        cout << "[" << name << "] No wallet attached." << endl;
        return;
    }
    cout << "[" << name << "] ";
    wallet->topUp(amount, sim.isKycVerified());
}

void Subscriber::chargeUsage(double amount) {
    if (!account || !wallet) {
        cout << "[" << name << "] Missing account or wallet." << endl;
        return;
    }
    cout << "[" << name << "] ";
    account->applyCharge(wallet, amount);
}

void Subscriber::chargeFromAttachedUsage() {
    if (!latestUsage) {
        cout << "[" << name << "] No CDR usage record attached." << endl;
        return;
    }
    double cost = latestUsage->calculateCost();
    cout << "[" << name << "] CDR " << latestUsage->getRecordID()
         << " cost: $" << cost << endl;
    chargeUsage(cost);
}

void Subscriber::requestEmergencyLoan(double amount) {
    if (!wallet) {
        cout << "[" << name << "] No wallet attached." << endl;
        return;
    }
    cout << "[" << name << "] ";
    wallet->requestEmergencyBalance(amount, sim.isKycVerified());
}

void Subscriber::displayProfile() const {
    cout << "----------------------------------------" << endl;
    cout << "Name:     " << name << endl;
    cout << "Phone:    " << sim.getPhoneNumber() << endl;
    cout << "IMSI:     " << sim.getImsi() << endl;
    cout << "KYC:      " << (sim.isKycVerified() ? "Verified" : "Not Verified") << endl;
    cout << "Account:  " << (account ? account->getPlanName() + " (" + account->getAccountId() + ")" : "None") << endl;
    cout << "Balance:  $" << (wallet ? wallet->getBalance() : 0.0) << endl;
    if (latestUsage) {
        cout << "CDR Ref:  " << latestUsage->getRecordID() << " ($" << latestUsage->calculateCost() << ")" << endl;
    }
    if (latestInvoice) {
        cout << "Invoice:  Attached" << endl;
    }
    cout << "----------------------------------------" << endl;
}