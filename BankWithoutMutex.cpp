#include <random>

#include "BankWithoutMutex.h"

/////////////////////////////////////////////////////////////////////////

using namespace IDIS;

std::string BankWithoutMutex::makeAccountNumber()
{
    static thread_local std::mt19937_64 gen(std::random_device{}());

    std::uniform_int_distribution<long long> dist(
        10000000000000LL,
        99999999999999LL);

    return std::to_string(dist(gen));
}

std::int64_t BankWithoutMutex::getBalance(std::string accountNumber) const
{
    auto accountIter = accounts.find(accountNumber);

    if (accountIter == accounts.end())
    {
        return false;
    }

    const BankAccountWithoutMutex& account = accountIter->second;

    return account.getBalance();
}

bool BankWithoutMutex::transferMoney(std::string from, std::string to, int64_t amount)
{
    if (from == to)
    {
        return false;
    }

    auto fromIter = accounts.find(from);
    auto toIter = accounts.find(to);

    if (fromIter == accounts.end() || toIter == accounts.end())
    {
        return false;
    }

    BankAccountWithoutMutex& fromAccount = fromIter->second;
    BankAccountWithoutMutex& toAccount = toIter->second;

    if (amount > fromAccount.getBalance())
    {
        return false;
    }

    fromAccount.transferTo(toAccount, amount);

    return true;
}

bool BankWithoutMutex::depositMoney(std::string accountNumber, int64_t amount)
{
    if (amount <= 0)
    {
        return false;
    }

    auto accountIter = accounts.find(accountNumber);

    if (accountIter == accounts.end())
    {
        return false;
    }

    BankAccountWithoutMutex& account = accountIter->second;

    return account.deposit(amount);
}

bool BankWithoutMutex::withdrawMoney(std::string accountNumber, int64_t amount)
{
    if (amount <= 0)
    {
        return false;
    }

    auto accountIter = accounts.find(accountNumber);

    if (accountIter == accounts.end())
    {
        return false;
    }

    BankAccountWithoutMutex& account = accountIter->second;

    return account.withdraw(amount);
}

std::string BankWithoutMutex::accountOpen(long ownerId, std::string ownerName)
{
    while (true)
    {
        std::string accountNumber = makeAccountNumber();

        if (accounts.try_emplace(accountNumber, ownerId, ownerName, accountNumber).second)
        {
            return accountNumber;
        }
    }
}

/////////////////////////////////////////////////////////////////////////
//@}                                              //<---코드 그룹 종료.
//<--- 한줄 띄우고.
//<--- 한줄 띄우고.
// <EOF>
//<--- 한줄 띄우고.
//<--- 한줄 띄우고.