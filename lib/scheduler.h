#pragma once

#include <vector>
#include <memory>
#include <any.h>

class BaseTask {
public:
    virtual Any& CompleteTask() = 0;

    virtual ~BaseTask() = default;    

    bool Complete() const {
        return complete_;
    }

    template <typename T>
    T& GetResult() {
        return result_.Get<T>();
    }
protected:
    bool complete_ = false;
    Any result_;
};
 
template <typename Func, typename First, typename Second> 
class Task : public BaseTask {
public:
    Task(Func&& func, First&& first, Second&& second) 
        : func_(std::forward<Func>(func)), first_(std::forward<First>(first)), second_(std::forward<Second>(second)) {} 

    Any& CompleteTask() override {
        result_ = invoke(func_, first_, second_);;
        complete_ = true;
        return result_;
    }
private:
    Func func_;
    First first_;
    Second second_;
};

template <typename Func, typename First> 
class Task<Func, First, void> : public BaseTask {
public:
    Task(Func&& func, First&& first) 
        : func_(std::forward<Func>(func)), first_(std::forward<First>(first)) {} 

    Any& CompleteTask() override {
        result_ = invoke(func_, first_);;
        complete_ = true;
        return result_;
    }
private:
    Func func_;
    First first_;
};

template <typename Func> 
class Task<Func, void, void> : public BaseTask {
public:
    Task(Func&& func) 
        : func_(std::forward<Func>(func)) {}  

    Any& CompleteTask() override {
        result_ = invoke(func_);;
        complete_ = true;
        return result_;
    }
private:
    Func func_;
};

template <typename T>
class FutureTask {
public:
    FutureTask(std::shared_ptr<BaseTask> task) : task_(task) {}

    operator T() const {
        if (!task_->Complete()) {
            task_->CompleteTask();
        }
        return task_->GetResult<T>();
    }
private:
    std::shared_ptr<BaseTask> task_;
};

template <typename Func, typename... Args>
Any invoke(Func&& func, Args&&... args) {
    return std::forward<Func>(func)(std::forward<Args>(args)...);
}

template <typename Func, typename Obj, typename Args>
Any invoke(Func Obj::* func, Obj& obj, Args&& args) {
    return (obj.*func)(std::forward<Args>(args));
}

template <typename Func, typename Obj>
Any invoke(Func Obj::* func, Obj& obj) {
    return (obj.*func)();
}

class TTaskScheduler {
public:
    template <typename Func, typename First, typename Second>
    size_t add(Func&& func, First&& first, Second&& second) {
        tasks_.emplace_back(std::make_shared<Task<Func, First, Second>>(std::forward<Func>(func), std::forward<First>(first),std::forward<Second>(second)));
        return tasks_.size() - 1;
    }

    template <typename Func, typename First>
    size_t add(Func&& func, First&& first) {
        tasks_.emplace_back(std::make_shared<Task<Func, First, void>>(std::forward<Func>(func), std::forward<First>(first)));
        return tasks_.size() - 1;
    }

    template <typename Func>
    size_t add(Func&& func) {
        tasks_.emplace_back(std::make_shared<Task<Func, void, void>>(std::forward<Func>(func)));
        return tasks_.size() - 1;
    }

    template <typename T>
    FutureTask<T> getFutureResult(size_t index) {
        return FutureTask<T>(tasks_[index]);
    }

    template <typename T>
    T getResult(size_t index) {
        if (!tasks_[index]->Complete()) {
            tasks_[index]->CompleteTask();
        }
        return tasks_[index]->GetResult<T>();
    }

    void executeAll() {
        for (auto& value : tasks_) {
            if (!value->Complete()) {
                value->CompleteTask();
            }
        }
    }
private:
    std::vector<std::shared_ptr<BaseTask>> tasks_;
};