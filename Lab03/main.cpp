#include <iostream>
#include <thread>
#include <mutex>
#include <string>

int coins = 101;
int Bob = 0;
int Tom = 0;
int reserve_coins = 0;
bool bob_turn = true;
bool print_steps = true;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins, bool is_bob)
{
    while (true)
    {
        m.lock();

        if (coins <= reserve_coins)
        {
            m.unlock();
            break;
        }

        if (bob_turn == is_bob)
        {
            --coins;
            ++thief_coins;
            bob_turn = !bob_turn;
            if (print_steps)
            {
                std::cout << name << ": Bob=" << (is_bob ? thief_coins : companion_coins)
                          << " Tom=" << (is_bob ? companion_coins : thief_coins)
                          << " remained=" << coins << "\n";
            }
        }

        m.unlock();
        std::this_thread::yield();
    }
}

void run_case(int count, bool show_steps)
{
    coins = count;
    Bob = 0;
    Tom = 0;
    reserve_coins = count % 2;
    bob_turn = true;
    print_steps = show_steps;

    std::cout << "\nIn bag: " << count << "\n";

    if (!show_steps)
    {
        m.lock();
        std::cout << "Start.\n";
        m.unlock();
    }

    std::thread bob(coin_sharing, "Bob", std::ref(Bob), std::ref(Tom), true);
    std::thread tom(coin_sharing, "Tom", std::ref(Tom), std::ref(Bob), false);
    bob.join();
    tom.join();

    if (show_steps)
    {
        std::cout << "Result: Bob=" << Bob << ", Tom=" << Tom
                  << ", deadman=" << coins << "\n";
    }
    else
    {
        std::cout << "Bob=" << Bob << ", Tom=" << Tom
                  << ", deadman=" << coins
                  << ", sum=" << Bob + Tom + coins << "\n";
    }
}

int main(int argc, char* argv[])
{
    if (argc > 1 && std::string(argv[1]) == "--all")
    {
        const int counts[] = {0, 1, 2, 5, 100, 101};
        for (int count : counts)
        {
            run_case(count, false);
        }
        return 0;
    }

    int count = 101;
    if (argc > 1)
    {
        try
        {
            count = std::stoi(argv[1]);
        }
        catch (...)
        {
            std::cerr << "Enter integer number of coins.\n";
            return 1;
        }
    }

    if (count < 0)
    {
        std::cerr << "Number can't be negative.\n";
        return 1;
    }

    run_case(count, true);
    return 0;
}
