#ifndef INCLUDE_CANGO_LATER_WORK_SHOULD_DO
#define INCLUDE_CANGO_LATER_WORK_SHOULD_DO

#include <concepts>
#include <functional>
#include <optional>
#include <utility>

namespace cango::later_work {
/// @brief 用于推迟任务执行的类，在类的实例中存储要执行的任务，当实例被销毁时执行任务，可以手动取消任务
/// @note
///     此类型的模板会检查给定的参数是否为可执行的函数对象，如果不是，则会导致编译错误。
///     此类型析构时是否抛出异常取决于给定的任务是否抛出异常
template<typename TWork>
    requires std::invocable<std::decay_t<TWork> >
class should_do {
    std::optional<std::decay_t<TWork> > work;

public:
    explicit should_do(TWork &&func)
        noexcept(std::is_nothrow_constructible_v<std::optional<std::decay_t<TWork> >, TWork &&>) :
        work(std::forward<TWork>(func)) {}

    should_do(const should_do &) = delete;

    should_do &operator=(const should_do &) = delete;

    should_do(should_do &&other)
        noexcept(std::is_nothrow_move_constructible_v<std::optional<std::decay_t<TWork> > >) :
        work(std::move(other.work)) { other.work.reset(); }

    should_do &operator=(should_do &&) = delete;

    void cancel() noexcept { work.reset(); }

    ~should_do() noexcept(std::is_nothrow_invocable_v<std::decay_t<TWork> >) {
        if (!work.has_value()) return;
        std::invoke(work.value());
    }
};
}

#endif//INCLUDE_CANGO_LATER_WORK_SHOULD_DO
