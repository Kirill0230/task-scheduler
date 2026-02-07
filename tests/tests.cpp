#include <scheduler.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

TEST(TTaskSchedulerTest, ZeroArg) {
    TTaskScheduler scheduler;
    auto id = scheduler.add([]() { return 1.3f; });
    EXPECT_EQ(scheduler.getResult<float>(id), 1.3f);
}

TEST(TTaskSchedulerTest, OneArg) {
    TTaskScheduler scheduler;
    float a = 3.123;
    auto id = scheduler.add([](float x) { return x * x; }, a);
    EXPECT_EQ(scheduler.getResult<float>(id),a * a);
}

TEST(TTaskSchedulerTest, TwoArg) {
    TTaskScheduler scheduler;
    float a = 10.5;
    float b = 100.5;
    auto id = scheduler.add([](float x, float y) { return x * y; }, a, b);
    EXPECT_EQ(scheduler.getResult<float>(id), a * b);
}

struct MultiNumber_Plus {
    int add(int a) const {
        return  15 * number + 5;
    }
    int number;
};

TEST(TTaskSchedulerTest, PointerMemberArg) {
    TTaskScheduler scheduler;

    MultiNumber_Plus add{100};

    auto id1 = scheduler.add(&MultiNumber_Plus::add, add, 5);

    scheduler.executeAll();
    EXPECT_EQ(scheduler.getResult<int>(id1), 1505);
}

struct MultiNumber {
    int add() const {
        return  15 * number;
    }
    int number;
};

TEST(TTaskSchedulerTest, PointerMember) {
    TTaskScheduler scheduler;

    MultiNumber add{100};

    auto id1 = scheduler.add(&MultiNumber::add, add);

    scheduler.executeAll();
    EXPECT_EQ(scheduler.getResult<int>(id1), 1500);
}

TEST(TTaskSchedulerTest, AnyThrow) {
    Any any = 100;

    ASSERT_THROW(any.Get<float>(), std::bad_cast);
}

TEST(TTaskSchedulerTest, FutureResult) {
    TTaskScheduler scheduler;
    float a = 1;
    float b = -2;
    float c = 0;

    auto id1 = scheduler.add([](float a, float c) {return -4 * a * c;}, a, c);

    auto id2 = scheduler.add([](float b, float v) {return b * b + v;}, b, scheduler.getFutureResult<float>(id1));

    auto id3 = scheduler.add([](float b, float d) {return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id4 = scheduler.add([](float b, float d) {return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id5 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id3));

    auto id6 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id4));

    scheduler.executeAll();

    EXPECT_FLOAT_EQ(scheduler.getResult<float>(id5), 2.0f);
    EXPECT_FLOAT_EQ(scheduler.getResult<float>(id6), 0.0f);
}