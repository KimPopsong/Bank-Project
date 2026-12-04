#include "BankAccount.h" //<---현재 모듈이 위치한 동일 디렉토리 경로 헤더 파일 위치.
                         //<---한줄 띄우고.
//////////////////////////////////////////////////////////////// <---코드 섹션 나눔.

using namespace Idis;

BankAccount::BankAccount(long ownerId, std::string ownerName, std::string accountNumber, std::int64_t balance) 
    : _ownerId(ownerId)
    , _ownerName(ownerName)
    , _accountNumber(accountNumber)
    , _balance(balance)
    , _accountMutex()
 {

 }

std::int64_t BankAccount::getBalance() const
{
    return _balance;
}

bool BankAccount::transferTo(BankAccount& toAccount, int64_t amount)
{
    if (this == &toAccount || amount <= 0) {
        return false;
    }

    std::scoped_lock lock(_accountMutex, toAccount._accountMutex);

    if (amount > std::numeric_limits<std::int64_t>::max() - toAccount._balance) {
        return false;
    }

    if (amount > this->_balance) {
        return false;
    }

    toAccount._balance += amount;
    this->_balance -= amount;

    return true;
}

bool BankAccount::deposit(std::int64_t amount)
{
    if (amount <= 0) {
        return false;
    }

    std::lock_guard<std::mutex> lock(_accountMutex);

    if (amount > std::numeric_limits<std::int64_t>::max() - _balance) {
        return false;
    }

    _balance += amount;

    return true;
}

bool BankAccount::withdraw(std::int64_t amount)
{
    if (amount <= 0) {
        return false;
    }

    std::lock_guard<std::mutex> lock(_accountMutex);

    if (amount > _balance) {
        return false;
    }

    _balance -= amount;

    return true;
}
//<---한줄 띄우고.
//<---한줄 띄우고.
// <EOF>
//<---한줄 띄우고.
//<---한줄 띄우고.