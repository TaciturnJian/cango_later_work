# cango.later_work

![cpp_standard](https://img.shields.io/badge/c++-23-green) 

## 介绍 Introduction

用于推迟清理、内存回收等任务的工具，使得这些任务能够出现在与它们管理的资源相同的作用域内，让资源管理更直观。

tools that defer jobs like cleaning or deallocating so that they can appear within the same scope as the resource they are managing, and thus be more intuitive to use.

这些工具最主要的用途是把资源的获取和回收相关的代码放在一起，减少出错的可能性：

The main use of these tools, is putting the code for acquiring and releasing resources together, leading to less possibility of errors:

```c++
void without_later_task() {
    const auto handle = acquire_resource();
    
    try {
        // do some work
    }
    catch (const std::exception& e) {
        // handle exception
        return;
    }
    
    release_resource(handle);
}

void with_later_work() {
    const auto handle = acquire_resource();
    later_work::must_do release_handle([&handle] { release_resource(handle); });
    
    try {
        // do some work
    }
    catch (const std::exception& e) {
        // handle exception
        return;
    }
}
```

## 工具类 Tool Classes

[cango::later_work::must_do](./include/cango/later_work/must_do.hpp) - 用于推迟执行某个任务，直到作用域结束。 Used to defer a task until the end of the scope.

[cango::later_work::should_do](./include/cango/later_work/should_do.hpp) - 用于推迟执行某个任务，直到作用域结束，你可以手动取消这个任务。 Used to defer a task until the end of the scope, but you can manually cancel it.

[cango::later_work::stacked_do](./include/cango/later_work/stacked_do.hpp) - 用于推迟执行某个任务，直到作用域结束，你可以手动取消任务，并且可以在同一作用域内添加多个这样的任务。 Used to defer a task until the end of the scope, but you can manually cancel it, and you can add multiple such tasks in the same scope.

你可以把它们当成标准库中 `std::scope_exit` 的自定义版本，`must_do` 不允许取消，`stacked_do` 允许添加多个任务。

You can use them as custom versions of `std::scope_exit` in the standard library, where `must_do` does not allow cancellation, and `stacked_do` allows adding multiple tasks.

## 许可证 License

[MIT License](./LICENSE)
