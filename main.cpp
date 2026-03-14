#include <iostream>
#include "src/Object_Pool.cpp"

int main()
{
    Object_Pool pool;

    auto* node1 = pool.acquire();
    auto* node2 = pool.acquire();
    auto* node3 = pool.acquire();
    auto* node4 = pool.acquire();
    auto* node5 = pool.acquire();

    if (node1 != nullptr)
    {
        node1->value = 10;
        std::cout << "node1 acquired, value = " << node1->value << '\n';
    }

    if (node2 != nullptr)
    {
        node2->value = 20;
        std::cout << "node2 acquired, value = " << node2->value << '\n';
    }

    if (node3 != nullptr)
    {
        node3->value = 30;
        std::cout << "node3 acquired, value = " << node3->value << '\n';
    }

    if (node4 != nullptr)
    {
        node4->value = 40;
        std::cout << "node4 acquired, value = " << node4->value << '\n';
    }

    if (node5 == nullptr)
    {
        std::cout << "node5 acquire failed: pool is empty\n";
    }

    pool.release(node2);
    std::cout << "node2 released\n";

    auto* node6 = pool.acquire();
    if (node6 != nullptr)
    {
        std::cout << "node6 acquired after release, value = " << node6->value << '\n';
    }

    pool.release(node1);
    pool.release(node3);
    pool.release(node4);
    pool.release(node6);

    std::cout << "all nodes released back to pool\n";

    return 0;
}