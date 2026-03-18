#include <iostream>

#include <cango/later_work.hpp>

namespace {
using namespace cango;

void test_must_do() {
    std::cout << "=== test_must_do begin ===\n";
    {
        // 在作用域结束时自动执行
        later_work::must_do must([] { std::cout << "must_do: executed on destruction\n"; });
        std::cout << "Inside must_do scope\n";
    }
    std::cout << "After must_do scope\n";
    std::cout << "=== test_must_do end ===\n\n";
}

void test_should_do() {
    std::cout << "=== test_should_do begin ===\n";

    // 1) 未取消的示例 —— 在析构时执行
    {
        later_work::should_do do_it([] { std::cout << "should_do (not canceled): executed on destruction\n"; });
        std::cout << "Created should_do (not canceled)\n";
    }

    // 2) 取消的示例 —— cancel() 后不执行
    {
        later_work::should_do do_it([] { std::cout << "should_do (canceled): you should NOT see this\n"; });
        std::cout << "Created should_do (will cancel)\n";
        do_it.cancel();
    }

    // 3) 移动构造 —— 原对象不应执行，被移动到的新对象在析构时执行
    {
        later_work::should_do a([] { std::cout << "should_do (moved): executed by moved-to object\n"; });
        std::cout << "Moving should_do into b\n";
        later_work::should_do b(std::move(a)); // a.work reset() in move ctor
    }

    std::cout << "=== test_should_do end ===\n\n";
}

void test_stacked_do() {
    std::cout << "=== test_stacked_do begin ===\n";

    // 测试 LIFO 顺序（后进先出）
    {
        later_work::stacked_do stack;
        stack.emplace([] { std::cout << "stacked_do: first (pushed first)\n"; });
        stack.emplace([] { std::cout << "stacked_do: second (pushed second)\n"; });
        stack.emplace([] { std::cout << "stacked_do: third (pushed third)\n"; });

        std::cout << "Leaving stacked_do scope — destructor should execute in LIFO order (third, second, first)\n";
    }

    std::cout << "After stacked_do scope\n\n";

    // 测试 pop() 手动弹出和 cancel()
    {
        later_work::stacked_do<> stack;
        stack.emplace([] { std::cout << "stacked_do: will remain and run on destruction\n"; });
        stack.emplace([] { std::cout << "stacked_do: will be popped (should NOT run on destruction)\n"; });

        std::cout << "Calling pop() once — top item popped and should NOT run\n";
        stack.pop(); // 移除 top（the second one pushed）
        // 当作用域结束时，剩下的会按 LIFO 顺序执行
    }

    std::cout << "After manual pop example\n\n";

    // cancel() 应当清空所有任务并不执行它们
    {
        later_work::stacked_do<> stack;
        stack.emplace([] { std::cout << "stacked_do: canceled1 (should NOT run)\n"; });
        stack.emplace([] { std::cout << "stacked_do: canceled2 (should NOT run)\n"; });
        std::cout << "Calling cancel() — nothing should execute on destruction\n";
        stack.cancel();
    }

    std::cout << "After cancel example\n";
    std::cout << "=== test_stacked_do end ===\n\n";
}
}

int main() {
    test_must_do();
    test_should_do();
    test_stacked_do();

    return 0;
}
