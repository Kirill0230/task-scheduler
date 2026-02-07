#include <memory>

class Any {
public:
    Any() = default;

    template <typename T>
    Any(T&& value) : ptr_(std::make_shared<Derived<T>>(std::forward<T>(value))) {}

    template <typename T>
    Any& operator=(T&& value) {
        ptr_ = std::make_shared<Derived<T>>(std::forward<T>(value));
        return *this;
    }

    template<typename T>
    T& Get() {
        Derived<T>* ptr = dynamic_cast<Derived<T>*>(ptr_.get());\
        if (!ptr) {
            throw std::bad_cast{};
        }
        return ptr->value_;
    }

private:
    struct Base {
        virtual ~Base() = default;
    };

    template <typename T>
    struct Derived : Base {
        T value_;
        Derived(const T& value) : value_(value) {}
    };

    std::shared_ptr<Base> ptr_;
};
