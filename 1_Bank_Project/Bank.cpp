#include <random>

#include "Bank.h"

/////////////////////////////////////////////////////////////////////////

using namespace Idis;

Bank::Bank(std::string bankName, std::string bankCode)
    : _bankName(bankName)
    , _bankCode(bankCode)
    , _accounts()
    , _accountsMutex()
{

}

std::string Bank::makeAccountNumber()
{
    static thread_local std::mt19937_64 gen(std::random_device{}());

    std::uniform_int_distribution<long long> dist(10000000000000LL, 99999999999999LL);

    return std::to_string(dist(gen));
}

std::int64_t Bank::getBalance(std::string accountNumber) const
{
    auto accountIter = _accounts.find(accountNumber);

    if (accountIter == _accounts.end()) {
        return false;
    }

    const BankAccount& account = accountIter->second;

    return account.getBalance();
}

bool Bank::transferMoney(std::string from, std::string to, int64_t amount)
{
    if (from == to) {
        return false;
    }

    auto fromIter = _accounts.find(from);
    auto toIter = _accounts.find(to);

    if (fromIter == _accounts.end() || toIter == _accounts.end()) {
        return false;
    }

    BankAccount& fromAccount = fromIter->second;
    BankAccount& toAccount = toIter->second;

    if (amount > fromAccount.getBalance()) {
        return false;
    }

    return fromAccount.transferTo(toAccount, amount);
}

bool Bank::depositMoney(std::string accountNumber, int64_t amount)
{
    if (amount <= 0) {
        return false;
    }

    std::unique_lock<std::mutex> lock(_accountsMutex);

    auto accountIter = _accounts.find(accountNumber);

    if (accountIter == _accounts.end()) {
        return false;
    }

    lock.unlock();

    BankAccount& account = accountIter->second;

    return account.deposit(amount);
}

bool Bank::withdrawMoney(std::string accountNumber, int64_t amount)
{
    if (amount <= 0) {
        return false;
    }

    std::unique_lock<std::mutex> lock(_accountsMutex);

    auto accountIter = _accounts.find(accountNumber);

    if (accountIter == _accounts.end()) {
        return false;
    }

    lock.unlock();

    BankAccount& account = accountIter->second;

    return account.withdraw(amount);
}

std::string Bank::accountOpen(long ownerId, std::string ownerName)
{
    while (true) {
        std::string accountNumber = makeAccountNumber();

        std::lock_guard<std::mutex> lock(_accountsMutex);
        if (_accounts.try_emplace(accountNumber, ownerId, ownerName, accountNumber, 0).second) {
            return accountNumber;
        }
    }
}
//<--- 한줄 띄우고.
//<--- 한줄 띄우고.
// <EOF>
//<--- 한줄 띄우고.
//<--- 한줄 띄우고.