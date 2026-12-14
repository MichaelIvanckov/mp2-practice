#include "stack.h"

template<typename T>
Stack<T>::Stack(size_t)
{
}

template<typename T>
Stack<T>::Stack(const Stack<T>&)
{
}

template<typename T>
Stack<T>::Stack(Stack<T>&&)
{
}

template<typename T>
Stack<T>::~Stack()
{
}

template<typename T>
void Stack<T>::push(const T&)
{
}

template<typename T>
void Stack<T>::pop()
{
}

template<typename T>
T Stack<T>::top() const
{
	return T();
}

template<typename T>
bool Stack<T>::is_full() const
{
	return false;
}

template<typename T>
bool Stack<T>::is_empty() const
{
	return false;
}
