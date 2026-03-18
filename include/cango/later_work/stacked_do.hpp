#ifndef INCLUDE_CANGO_LATER_WORK_STACKED_DO
#define INCLUDE_CANGO_LATER_WORK_STACKED_DO

#include <functional>
#include <stack>
#include <type_traits>
#include <utility>

namespace cango::later_work {
/// @brief 用于推迟一系列任务执行的类，在类的实例中存储要执行的任务，当实例被销毁时按栈顺序先入后出执行任务，可以手动取消任务
/// @note
///     此类型的模板会检查给定的参数是否为可执行的函数对象，如果不是，则会导致编译错误。
template<typename TWork = std::function<void()> >
    requires std::is_invocable_v<std::decay_t<TWork> >
class stacked_do {
    std::stack<std::decay_t<TWork> > works;

public:
    stacked_do() noexcept(std::is_nothrow_default_constructible_v<std::stack<std::decay_t<TWork> > >) = default;

    explicit stacked_do(std::stack<std::decay_t<TWork> > stack)
        noexcept(std::is_nothrow_move_constructible_v<std::stack<std::decay_t<TWork> > >) :
        works(std::move(stack)) {}

    stacked_do(const stacked_do &) = delete;

    stacked_do &operator=(const stacked_do &) = delete;

    stacked_do(stacked_do &&other)
        noexcept(std::is_nothrow_move_constructible_v<std::stack<std::decay_t<TWork> > >) :
        works(std::move(other.works)) {}

    stacked_do &operator=(stacked_do &&) = delete;

    #pragma region container operations

    void emplace(TWork &&func) noexcept(noexcept(works.emplace(std::forward<TWork>(func)))) { works.emplace(std::forward<TWork>(func)); }

    void pop() noexcept(noexcept(works.pop())) { works.pop(); }

    [[nodiscard]] auto &top() noexcept(noexcept(works.top())) { return works.top(); }

    [[nodiscard]] const auto &top() const noexcept(noexcept(works.top())) { return works.top(); }

    [[nodiscard]] bool empty() const noexcept(noexcept(works.empty())) { return works.empty(); }

    #pragma endregion

    void cancel() noexcept(noexcept(works.empty()) && noexcept(works.top())) { while (!works.empty()) works.pop(); }

    ~stacked_do() noexcept(noexcept(cancel()) && noexcept(works.pop())) {
        //TODO 这里对于 std::stack 的异常检查需要进一步处理
        while (!works.empty()) {
            try { std::invoke(works.top()); }
            catch (...) {}
            works.pop();
        }
    }
};
}

#endif//INCLUDE_CANGO_LATER_WORK_STACKED_DO
