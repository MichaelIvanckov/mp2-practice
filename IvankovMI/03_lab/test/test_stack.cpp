#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "stack.h"



// Вспомогательные типы:
namespace {
// Тип, который считает живые объекты: помогает проверить освобождение
// памяти в деструкторе Stack. Не моя идея, но полезна для тестов.
struct LifetimeTracker {
    int value;
    static inline int alive = 0;

    LifetimeTracker() : value(0) { ++alive; }
    explicit LifetimeTracker(int v) : value(v) { ++alive; }
    LifetimeTracker(const LifetimeTracker& other) : value(other.value) { ++alive; }
    LifetimeTracker(LifetimeTracker&& other) noexcept : value(other.value) { ++alive; }
    LifetimeTracker& operator=(const LifetimeTracker&) = default;
    LifetimeTracker& operator=(LifetimeTracker&&) noexcept = default;
    ~LifetimeTracker() { --alive; }
};
}



// Тесты:

TEST(StackTest, NewStackIsEmptyAndNotFull) {
    Stack<int> stack(3);

    EXPECT_TRUE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());
}

TEST(StackTest, ZeroCapacityStackIsBothEmptyAndFull) {
    Stack<int> stack(0);

    EXPECT_TRUE(stack.is_empty());
    EXPECT_TRUE(stack.is_full());
}

TEST(StackTest, PushMakesValueTopAndUpdatesState) {
    Stack<int> stack(3);

    stack.push(10);
    EXPECT_EQ(stack.top(), 10);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    stack.push(20);
    EXPECT_EQ(stack.top(), 20);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    stack.push(30);
    EXPECT_EQ(stack.top(), 30);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_TRUE(stack.is_full());
}

TEST(StackTest, PopRemovesTopAndExposesPreviousValue) {
    Stack<int> stack(4);
    stack.push(1);
    stack.push(2);
    stack.push(3);

    stack.pop();
    EXPECT_EQ(stack.top(), 2);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    stack.pop();
    EXPECT_TRUE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());
}

TEST(StackTest, TopPeeksWithoutChangingStack) {
    Stack<int> stack(3);
    stack.push(5);
    stack.push(7);

    const Stack<int>& constStack = stack;

    EXPECT_EQ(constStack.top(), 7);
    EXPECT_EQ(constStack.top(), 7);
    EXPECT_FALSE(constStack.is_empty());
    EXPECT_FALSE(constStack.is_full());

    EXPECT_EQ(stack.top(), 7);
    stack.pop();
    EXPECT_EQ(constStack.top(), 5);
}

TEST(StackTest, PoppedSlotCanBeReused) {
    Stack<int> stack(3);
    stack.push(1);
    stack.push(2);
    stack.push(3);
    ASSERT_TRUE(stack.is_full());

    stack.pop();
    EXPECT_FALSE(stack.is_full());
    EXPECT_EQ(stack.top(), 2);

    stack.push(4);
    EXPECT_TRUE(stack.is_full());
    EXPECT_EQ(stack.top(), 4);

    stack.pop();
    EXPECT_EQ(stack.top(), 2);
    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    stack.pop();
    EXPECT_TRUE(stack.is_empty());
}

TEST(StackTest, DuplicateValuesAreStoredSeparately) {
    Stack<int> stack(3);
    stack.push(5);
    stack.push(5);
    stack.push(5);
    ASSERT_TRUE(stack.is_full());

    for (int i = 0; i < 3; ++i) {
        ASSERT_FALSE(stack.is_empty());
        EXPECT_EQ(stack.top(), 5);
        stack.pop();
    }
    EXPECT_TRUE(stack.is_empty());
}

TEST(StackTest, PushCopiesValueAndSupportsStrings) {
    Stack<std::string> stack(2);
    std::string value = "first";

    stack.push(value);
    value = "changed";

    EXPECT_EQ(stack.top(), "first");

    stack.push("second");
    EXPECT_TRUE(stack.is_full());
    EXPECT_EQ(stack.top(), "second");

    stack.pop();
    EXPECT_EQ(stack.top(), "first");
}

TEST(StackTest, RepeatedFillAndDrainPreservesLifoOrder) {
    constexpr int capacity = 32;
    Stack<int> stack(capacity);

    for (int cycle = 0; cycle < 4; ++cycle) {
        for (int i = 0; i < capacity; ++i) {
            ASSERT_FALSE(stack.is_full());
            const int value = cycle * capacity + i;
            stack.push(value);
            ASSERT_FALSE(stack.is_empty());
            EXPECT_EQ(stack.top(), value);
        }
        EXPECT_TRUE(stack.is_full());

        for (int i = capacity - 1; i >= 0; --i) {
            ASSERT_FALSE(stack.is_empty());
            EXPECT_EQ(stack.top(), cycle * capacity + i);
            stack.pop();
        }
        EXPECT_TRUE(stack.is_empty());
        EXPECT_FALSE(stack.is_full());
    }
}

TEST(StackCopyTest, CopyConstructorCopiesContentsAndCapacity) {
    Stack<int> original(3);
    original.push(1);
    original.push(2);

    Stack<int> copy(original);
    ASSERT_FALSE(copy.is_empty());
    EXPECT_EQ(copy.top(), 2);
    EXPECT_FALSE(copy.is_full());

    // Изменение оригинала не должно затрагивать копию.
    original.pop();
    original.push(30);
    EXPECT_EQ(original.top(), 30);
    EXPECT_EQ(copy.top(), 2);
    EXPECT_FALSE(copy.is_full());

    // Копия наследует вместимость оригинала, равную трём элементам.
    copy.push(3);
    EXPECT_TRUE(copy.is_full());
    EXPECT_EQ(copy.top(), 3);
    EXPECT_FALSE(original.is_full());
    EXPECT_EQ(original.top(), 30);

    original.pop();
    EXPECT_EQ(original.top(), 1);
    EXPECT_EQ(copy.top(), 3);

    copy.pop();
    EXPECT_EQ(copy.top(), 2);
    copy.pop();
    EXPECT_EQ(copy.top(), 1);
    copy.pop();
    EXPECT_TRUE(copy.is_empty());
    EXPECT_FALSE(original.is_empty());
}

TEST(StackCopyTest, CopyConstructorOfEmptyStackKeepsCapacity) {
    Stack<int> original(2);

    Stack<int> copy(original);
    EXPECT_TRUE(copy.is_empty());
    EXPECT_FALSE(copy.is_full());

    copy.push(10);
    EXPECT_FALSE(copy.is_empty());
    EXPECT_FALSE(copy.is_full());
    EXPECT_EQ(copy.top(), 10);

    copy.push(20);
    EXPECT_TRUE(copy.is_full());
    EXPECT_EQ(copy.top(), 20);
    EXPECT_TRUE(original.is_empty());
    EXPECT_FALSE(original.is_full());
}

TEST(StackCopyTest, CopyAssignmentReplacesDestinationAndCopiesCapacity) {
    Stack<int> source(3);
    source.push(1);
    source.push(2);

    Stack<int> destination(5);
    destination.push(90);
    destination.push(91);
    destination.push(92);
    destination.push(93);

    destination = source;
    ASSERT_FALSE(destination.is_empty());
    EXPECT_EQ(destination.top(), 2);
    EXPECT_FALSE(destination.is_full());

    // Вместимость назначаемого стека равна вместимости источника (3),
    // а не прежней вместимости приёмника (5).
    destination.push(3);
    EXPECT_TRUE(destination.is_full());
    EXPECT_EQ(destination.top(), 3);
    EXPECT_FALSE(source.is_full());
    EXPECT_EQ(source.top(), 2);

    // Стеки должны владеть независимыми буферами.
    destination.pop();
    destination.pop();
    destination.push(30);
    EXPECT_EQ(destination.top(), 30);
    EXPECT_EQ(source.top(), 2);

    source.push(3);
    EXPECT_TRUE(source.is_full());
    EXPECT_FALSE(destination.is_full());
    EXPECT_EQ(source.top(), 3);
    EXPECT_EQ(destination.top(), 30);

    // Старое содержимое приёмника заменено, а не дописано к новому.
    destination.pop();
    EXPECT_EQ(destination.top(), 1);
    destination.pop();
    EXPECT_TRUE(destination.is_empty());
    EXPECT_TRUE(source.is_full());
}

TEST(StackCopyTest, CopyAssignmentWorksForEmptyDestination) {
    Stack<int> source(2);
    source.push(7);
    source.push(8);

    Stack<int> destination(1);
    destination = source;

    ASSERT_FALSE(destination.is_empty());
    EXPECT_TRUE(destination.is_full());
    EXPECT_EQ(destination.top(), 8);

    source.pop();
    EXPECT_EQ(source.top(), 7);
    EXPECT_TRUE(destination.is_full());
    EXPECT_EQ(destination.top(), 8);

    destination.pop();
    EXPECT_EQ(destination.top(), 7);
}

TEST(StackCopyTest, CopyAssignmentCanBeChained) {
    Stack<int> first(2);
    Stack<int> second(2);
    Stack<int> source(2);
    first.push(10);
    second.push(20);
    source.push(30);
    source.push(40);

    const Stack<int>& assignmentResult = (second = source);
    EXPECT_EQ(&assignmentResult, &second);

    first = assignmentResult;
    EXPECT_TRUE(first.is_full());
    EXPECT_TRUE(second.is_full());
    EXPECT_EQ(first.top(), 40);
    EXPECT_EQ(second.top(), 40);
    EXPECT_EQ(source.top(), 40);

    first.pop();
    EXPECT_EQ(first.top(), 30);
    EXPECT_EQ(second.top(), 40);

    second.pop();
    EXPECT_EQ(second.top(), 30);
    EXPECT_EQ(source.top(), 40);
}

TEST(StackCopyTest, SelfCopyAssignmentPreservesStack) {
    Stack<int> stack(3);
    stack.push(1);
    stack.push(2);

    const Stack<int>& assignmentResult = (stack = stack);
    EXPECT_EQ(&assignmentResult, &stack);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());
    EXPECT_EQ(stack.top(), 2);

    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    stack.pop();
    EXPECT_TRUE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    stack.push(7);
    EXPECT_EQ(stack.top(), 7);
}

TEST(StackMoveTest, MoveConstructorTransfersContentsAndCapacity) {
    Stack<std::string> source(3);
    source.push("one");
    source.push("two");

    Stack<std::string> moved(std::move(source));
    ASSERT_FALSE(moved.is_empty());
    EXPECT_FALSE(moved.is_full());
    EXPECT_EQ(moved.top(), "two");

    moved.push("three");
    EXPECT_TRUE(moved.is_full());
    EXPECT_EQ(moved.top(), "three");
    moved.pop();
    EXPECT_EQ(moved.top(), "two");
    moved.pop();
    EXPECT_EQ(moved.top(), "one");
    moved.pop();
    EXPECT_TRUE(moved.is_empty());

    // Перемещённый из объекта стек остаётся пригодным для присваивания.
    source = Stack<std::string>(2);
    source.push("fresh");
    EXPECT_FALSE(source.is_empty());
    EXPECT_FALSE(source.is_full());
    EXPECT_EQ(source.top(), "fresh");
}

TEST(StackMoveTest, MoveConstructorOfEmptyStackTransfersCapacity) {
    Stack<int> source(2);

    Stack<int> moved(std::move(source));
    EXPECT_TRUE(moved.is_empty());
    EXPECT_FALSE(moved.is_full());

    moved.push(1);
    EXPECT_FALSE(moved.is_full());
    moved.push(2);
    EXPECT_TRUE(moved.is_full());
    EXPECT_EQ(moved.top(), 2);
}

TEST(StackMoveTest, MoveAssignmentReplacesDestinationAndTransfersCapacity) {
    Stack<std::string> source(3);
    source.push("a");
    source.push("b");

    Stack<std::string> destination(1);
    destination.push("old");

    const Stack<std::string>& assignmentResult =
        (destination = std::move(source));
    EXPECT_EQ(&assignmentResult, &destination);

    ASSERT_FALSE(destination.is_empty());
    EXPECT_EQ(destination.top(), "b");
    EXPECT_FALSE(destination.is_full());

    // Вместимость перешла от источника (3), старое значение удалено.
    destination.push("c");
    EXPECT_TRUE(destination.is_full());
    EXPECT_EQ(destination.top(), "c");

    destination.pop();
    EXPECT_EQ(destination.top(), "b");
    destination.pop();
    EXPECT_EQ(destination.top(), "a");
    destination.pop();
    EXPECT_TRUE(destination.is_empty());
    EXPECT_FALSE(destination.is_full());

    // Перемещённый из объекта стек остаётся пригодным для присваивания.
    source = Stack<std::string>(1);
    source.push("fresh");
    EXPECT_TRUE(source.is_full());
    EXPECT_EQ(source.top(), "fresh");
}

TEST(StackMoveTest, MoveAssignmentWorksForEmptyDestination) {
    Stack<int> source(2);
    source.push(10);
    source.push(20);

    Stack<int> destination(3);
    destination = std::move(source);

    ASSERT_FALSE(destination.is_empty());
    EXPECT_TRUE(destination.is_full());
    EXPECT_EQ(destination.top(), 20);

    destination.pop();
    EXPECT_EQ(destination.top(), 10);
    destination.pop();
    EXPECT_TRUE(destination.is_empty());
    EXPECT_FALSE(destination.is_full());
}

TEST(StackDestructorTest, DestructorReleasesAllStoredElements) {
    const int aliveBefore = LifetimeTracker::alive;

    {
        Stack<LifetimeTracker> stack(3);
        stack.push(LifetimeTracker(7));
        stack.push(LifetimeTracker(8));

        ASSERT_EQ(stack.top().value, 8);
        EXPECT_FALSE(stack.is_empty());
        EXPECT_FALSE(stack.is_full());
    }

    EXPECT_EQ(LifetimeTracker::alive, aliveBefore);
}
