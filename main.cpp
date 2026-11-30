#include <iostream>
#include <map>
#include <thread>
#include <vector>

#include "Bank.h"

/////////////////////////////////////////////////////////////////////////

using namespace IDIS;

const int THREAD_NUMBER = 1000;
const int MAX_ACCOUNT_NUMBER = 1;

int main()
{
    Bank bank("대성은행", "012345");
    std::map<int, std::string> accounts;

    std::vector<std::thread> threads;

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++) // 계좌 개설
    {
        accounts[i] = bank.accountOpen(i, std::string("김대성") + std::to_string(i));
    }

    for (int i = 0; i < THREAD_NUMBER; i++)
    {
        threads.emplace_back([&]()
                             {
            for (int j = 0; j < 100; j++)
            {
                bank.depositMoney(accounts[1], 1);
            } });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }

    threads.clear();

    for (int i = 1; i <= MAX_ACCOUNT_NUMBER; i++)
    {
        std::cout << i << "번 계좌 잔액 : " << bank.getBalance(accounts[i]) << std::endl;
    }
}