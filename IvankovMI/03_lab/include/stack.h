// Иванков М. И. (c)
// Специально для лабораторной работы на курсе ФИИТ ИИТММ ННГУ

#include <cstddef>
using namespace std;

template<typename T>
class Stack {

	int size, top_index;
	T* st;

public:
	Stack(size_t);
	Stack(const Stack<T>&);
	Stack(Stack<T>&&);
	~Stack();

	void push(const T&);
	void pop();
	T top() const;

	bool is_full() const;
	bool is_empty() const;

	const Stack<T>& operator=(const Stack<T>&);
	const Stack<T>& operator=(Stack<T>&&);
};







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

template<typename T>
const Stack<T>& Stack<T>::operator=(const Stack<T>&)
{
	return *this;
}

template<typename T>
const Stack<T>& Stack<T>::operator=(Stack<T>&&)
{
	return *this;
}
