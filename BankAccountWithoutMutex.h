#ifndef IDIS_BANK_ACCOUNT_WITHOUT_MUTEX_H
#define IDIS_BANK_ACCOUNT_WITHOUT_MUTEX_H

/////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.  //<--- 반드시 추가 할 것.
#if defined(_MSC_VER) && (_MSC_VER >= 1020) //<--- 반드시 추가 할 것.
#pragma once                                //<--- 반드시 추가 할 것.
#endif                                      //<--- 반드시 추가 할 것.

#include <cstdint>
#include <string>

/////////////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis
{

    class BankAccountWithoutMutex
    {
        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
         */
        BankAccountWithoutMutex() = delete;

        /**
         매개변수가 있는 생성자
         */
        BankAccountWithoutMutex(long ownerId, std::string ownerName, std::string accountNumber) : _ownerId(ownerId), _ownerName(ownerName), _accountNumber(accountNumber) {};

        /**
         복사 생성자.
         @param myObj 복사할 원본.
         */
        BankAccountWithoutMutex(const BankAccountWithoutMutex& myObj) = delete;
        BankAccountWithoutMutex& operator=(const BankAccountWithoutMutex& myObj) = delete;

        /**
         소멸자.
         */
        virtual ~BankAccountWithoutMutex() = default;
        //@}

        /**
         @name 속성.
         */
        //@{
    private:
        long _ownerId;
        std::string _ownerName;
        std::string _accountNumber;
        std::int64_t _balance = 0L;

    public:
        std::int64_t getBalance() const;
        bool transferTo(BankAccountWithoutMutex& toAccount, int64_t amount);
        bool deposit(std::int64_t amount);
        bool withdraw(std::int64_t amount);
        //@}
    };

} // namespace Idis

/////////////////////////////////////////////////////////////////////////

#endif // _BANK_ACCOUNT_WITHOUT_MUTEX_H
       //<--- 한줄 띄우고.
       //<--- 한줄 띄우고.
       // <EOF>
       //<--- 한줄 띄우고.
       //<--- 한줄 띄우고.