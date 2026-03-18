#ifndef INCLUDE_CANGO_LATER_WORK_MUST_DO
#define INCLUDE_CANGO_LATER_WORK_MUST_DO

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

namespace cango::later_work {
/// @brief 用于推迟任务执行的类，在类的实例中存储要执行的任务，当实例被销毁时执行任务
/// @note
///     此类型的模板会检查给定的参数是否为可执行的函数对象，如果不是，则会导致编译错误。
///     此类型析构时是否抛出异常取决于给定的任务是否抛出异常
template<typename TWork>
    requires std::invocable<std::decay_t<TWork> >
class must_do {
    std::decay_t<TWork> work;

public:
    explicit must_do(TWork &&func) :
        work(std::forward<TWork>(func)) {}

    must_do(const must_do &) = delete;

    must_do &operator=(const must_do &) = delete;

    must_do(must_do &&) = delete;

    must_do &operator=(must_do &&) = delete;

    ~must_do() noexcept(std::is_nothrow_invocable_v<std::decay_t<TWork> >) { std::invoke(work); }
};
}

#endif//INCLUDE_CANGO_LATER_WORK_MUST_DO
