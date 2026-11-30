#include <limits>

#include "BankAccountWithoutMutex.h" //<---현재 모듈이 위치한 동일 디렉토리 경로 헤더 파일 위치.
                                     //<---한줄 띄우고.
//////////////////////////////////////////////////////////////// <---코드 섹션 나눔.

using namespace IDIS;

std::int64_t BankAccountWithoutMutex::getBalance() const
{
    return balance;
}

bool BankAccountWithoutMutex::transferTo(BankAccountWithoutMutex& toAccount, int64_t amount)
{
    if (this == &toAccount || amount <= 0)
    {
        return false;
    }

    if (amount > std::numeric_limits<std::int64_t>::max() - toAccount.balance)
    {
        return false;
    }

    if (amount > this->balance)
    {
        return false;
    }

    toAccount.balance += amount;
    this->balance -= amount;

    return true;
}

bool BankAccountWithoutMutex::deposit(std::int64_t amount)
{
    if (amount <= 0)
    {
        return false;
    }

    if (amount > std::numeric_limits<std::int64_t>::max() - balance)
    {
        return false;
    }

    balance += amount;

    return true;
}

bool BankAccountWithoutMutex::withdraw(std::int64_t amount)
{
    if (amount <= 0)
    {
        return false;
    }

    if (amount > balance)
    {
        return false;
    }

    balance -= amount;

    return true;
}
//<---한줄 띄우고.
//<---한줄 띄우고.
// <EOF>
//<---한줄 띄우고.
//<---한줄 띄우고.