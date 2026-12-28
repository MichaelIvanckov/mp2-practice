#ifndef STACK_H__MIKLE
#define STACK_H__MIKLE

// Иванков М. И. (c)
// Специально для лабораторной работы на курсе ФИИТ ИИТММ ННГУ

#include <cstddef>
#include <stdexcept>
using namespace std;

template<typename T>
class Stack {

	int size, top_index;
	T* st;

public:
	Stack(size_t);
	Stack(const Stack<T>&);
	Stack(Stack<T>&&) noexcept;
	~Stack();

	void push(const T&);
	void pop();
	const T& top() const;

	bool is_full() const;
	bool is_empty() const;

	const Stack<T>& operator=(const Stack<T>&);
	const Stack<T>& operator=(Stack<T>&&) noexcept;
};







template<typename T>
Stack<T>::Stack(size_t capacity)
	: size(static_cast<int>(capacity)), top_index(-1),
	  st(capacity ? new T[capacity] : nullptr)
{
}

template<typename T>
Stack<T>::Stack(const Stack<T>& other)
	: size(other.size), top_index(other.top_index),
	  st(other.size ? new T[other.size] : nullptr)
{
	for (int i = 0; i <= top_index; ++i)
		st[i] = other.st[i];
}

template<typename T>
Stack<T>::Stack(Stack<T>&& other) noexcept
	: size(other.size), top_index(other.top_index), st(other.st)
{
	other.st = nullptr;
	other.size = 0;
	other.top_index = -1;
}

template<typename T>
Stack<T>::~Stack()
{
	delete[] st;
}

template<typename T>
void Stack<T>::push(const T& value)
{
	if (is_full())
		throw overflow_error("stack overflow");
	st[++top_index] = value;
}

template<typename T>
void Stack<T>::pop()
{
	if (is_empty())
		throw underflow_error("stack is empty");
	--top_index;
}

template<typename T>
const T& Stack<T>::top() const
{
	if (is_empty())
		throw underflow_error("stack is empty");
	return st[top_index];
}

template<typename T>
bool Stack<T>::is_full() const
{
	return top_index == size - 1;
}

template<typename T>
bool Stack<T>::is_empty() const
{
	return top_index == -1;
}

template<typename T>
const Stack<T>& Stack<T>::operator=(const Stack<T>& other)
{
	if (this != &other) {
		delete[] st;
		size = other.size;
		top_index = other.top_index;
		st = other.size ? new T[other.size] : nullptr;
		for (int i = 0; i <= top_index; ++i)
			st[i] = other.st[i];
	}
	return *this;
}

template<typename T>
const Stack<T>& Stack<T>::operator=(Stack<T>&& other) noexcept
{
	if (this != &other) {
		delete[] st;
		st = other.st;
		size = other.size;
		top_index = other.top_index;
		other.st = nullptr;
		other.size = 0;
		other.top_index = -1;
	}
	return *this;
}

#endif
