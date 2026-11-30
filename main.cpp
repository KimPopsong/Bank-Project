#include <iostream>
#include <map>
#include <thread>
#include <vector>

#include "Bank.h"
#include "BankWithoutMutex.h"

/////////////////////////////////////////////////////////////////////////

using namespace IDIS;

const int THREAD_NUMBER = 1000;
const int LOOP_NUMBER = 1000;
const int MAX_ACCOUNT_NUMBER = 1;

int main()
{
    Bank bank("대성은행", "012345");
    BankWithoutMutex bankWithoutMutex("뮤텍스없는은행", "000000");

    std::map<int, std::string> accounts;
    std::map<int, std::string> accountsWithoutMutex;

    std::vector<std::thread> threads;

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++) // mutex 적용 계좌 개설
    {
        accounts[i] = bank.accountOpen(i, std::string("김대성") + std::to_string(i));
        accountsWithoutMutex[i] = bankWithoutMutex.accountOpen(i, std::string("김대성_뮤텍스_없음") + std::to_string(i));
    }

    // 뮤텍스 적용 계좌 입금
    for (int i = 0; i < THREAD_NUMBER; i++)
    {
        threads.emplace_back([&]()
                             {
            for (int j = 0; j < LOOP_NUMBER; j++)
            {
                bank.depositMoney(accounts[1], 1);
            } });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }

    threads.clear();

    // 뮤텍스 미적용 계좌 입금
    for (int i = 0; i < THREAD_NUMBER; i++)
    {
        threads.emplace_back([&]()
                             {
            for (int j = 0; j < LOOP_NUMBER; j++)
            {
                bankWithoutMutex.depositMoney(accountsWithoutMutex[1], 1);
            } });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }

    threads.clear();

    std::cout << "Mutex 적용 계좌" << std::endl;
    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++)
    {
        std::cout << i << "번 계좌 잔액 : " << bank.getBalance(accounts.at(i)) << std::endl;
    }

    std::cout << "Mutex 미적용 계좌" << std::endl;
    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++)
    {
        std::cout << i << "번 계좌 잔액 : " << bankWithoutMutex.getBalance(accountsWithoutMutex.at(i)) << std::endl;
    }
}