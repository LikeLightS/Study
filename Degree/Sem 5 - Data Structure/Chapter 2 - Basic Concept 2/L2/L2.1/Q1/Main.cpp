/*
Write a program using a BankAccount class for a local bank. Include account number and
balance as the data members. Implement a constructor that accept an initial amount to open
an account. Include also the following overloaded operators to your class:
▪ The insertion operator (<<) to display a bank account’s information.
▪ The + operator that takes a double parameter to represent a deposit amount to be
added to the BankAccount balance.
▪ The – operator that takes a double parameter to represent a withdrawal amount to
be deducted from the BankAccount balance.
▪ The > and < operator that determine whether one account is less than or greater
than another based on the balance amount.
▪ The == operator that compares two BankAccount objects based on the account
number.
Write a main() function to test your class by performing the operations involving the
operations you have implemented above.
*/
#include <iostream>

class BankAccount{
private:
    int fAccountNumber;
    double fBalance;

public:
    BankAccount(int aAccountNumber = 0, double aBalance = 100.0) noexcept;

    friend std::ostream& operator<<(std::ostream &aOStream, const BankAccount &aBankAccount);

    BankAccount& operator+(double aValue);
    BankAccount& operator-(double aValue);

    bool operator>(const BankAccount &aBankAccount) const;
    bool operator<(const BankAccount &aBankAccount) const;
    bool operator==(const BankAccount &aBankAccount) const;
};


BankAccount::BankAccount(int aAccountNumber, double aBalance) noexcept
: fAccountNumber(aAccountNumber), fBalance(aBalance) {};

std::ostream& operator<<(std::ostream &aOStream, const BankAccount &aBankAccount){
    aOStream << "Account Number: " << aBankAccount.fAccountNumber << "\nBalance: " << aBankAccount.fBalance << std::endl;
    return aOStream;
}

BankAccount& BankAccount::operator+(double aValue) {
    this->fBalance += aValue;
    return *this;
}

BankAccount& BankAccount::operator-(double aValue) {
    this->fBalance -= aValue;
    return *this;
}

bool BankAccount::operator>(const BankAccount &aBankAccount) const{
    return this->fBalance > aBankAccount.fBalance;
}

bool BankAccount::operator<(const BankAccount &aBankAccount) const{
    return this->fBalance < aBankAccount.fBalance;
}

bool BankAccount::operator==(const BankAccount &aBankAccount) const{
    return this->fAccountNumber == aBankAccount.fAccountNumber;
}

int main(){
    BankAccount acc1(101101, 700.0);
    BankAccount acc2(200202, 1200.0);

    acc1 + 100;
    acc2 - 250;
    std::cout << "Acc1(700) + 100 value = " << acc1 << std::endl; 
    std::cout << "Acc2(1200) - 250 value = " << acc2 << std::endl; 

    std::cout << std::boolalpha;
    std::cout << "Acc1 (800) < Acc2(950) = " << (acc1 < acc2) << std::endl;
    std::cout << "Acc1 (800) > Acc2(950) = " << (acc1 > acc2) << std::endl;
    std::cout << "Acc1 (101101) == Acc2(200202) = " << (acc1 == acc2) << std::endl;
    return 0;
}