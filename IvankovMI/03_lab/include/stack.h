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
