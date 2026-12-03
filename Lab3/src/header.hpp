#include <iostream>
#include <cstdint>
#include "stdlib.h"

template <typename T>

class Queues
{
public:
	int len;
	int count = 0;
	T* stack;

	Queues() : len(0), stack(nullptr) {}
	Queues(int n)
	{
		len = n;
		stack = (T*)malloc(len * sizeof(T));
	}
	Queues(const Queues& other) // Copy
	{
		stack = (T*)malloc(other.len * sizeof(T));
		count = other.count;

		for (int i = 0; i < other.len; i++)
			stack[i] = other.stack[i];
	}
	Queues(Queues&& other) noexcept : len(other.len), stack(other.stack), count(other.count) //move
	{
		other.len = 0;
		other.stack = nullptr;
	}

	//////////////

	Queues& operator=(const Queues& other)
	{
		if (this->len == other.len)
		{
			if (this == &other)
				return *this;

			free(this->stack);

			len = other.len;
			for (int i = 0; i < other.len; i++)
				stack[i] = other.stack[i];
		}
		else
		{
			std::cout << "Len is different";
		}
	}

	void Push(const T& value)
	{
		if (count < len)
		{
			stack[len - count - 1] = value;
			count++;
		}
		else
		{
			std::cout << "Well-fed array";
		}
	}

	T Pop()
	{
		if (count <= 0)
		{
			std::cout << "Stack is empty\n"; return T{};
		}

		T v = stack[len - count];
		--count;
		return v;
	}

	std::string ToPolski(const std::string& badnum)
	{
		std::string output;
		Queues<char> ops((int)badnum.size() + 1);

		auto priority = [](char op) -> int {
			if (op == '+' || op == '-') return 1;
			if (op == '*' || op == '/') return 2;
			return 0;
			};

		for (char c : badnum)
		{
			if (std::isspace((unsigned char)c))
				continue;

			if (std::isdigit((unsigned char)c))
			{
				output += c; // одно число
			}
			else if (c == '(')
			{
				ops.Push(c);
			}
			else if (c == ')')
			{
				while (ops.count > 0 && ops.stack[ops.len - ops.count] != '(')
					output += ops.Pop();

				if (ops.count > 0) ops.Pop();
			}
			else if (c == '+' || c == '-' || c == '*' || c == '/')
			{
				while (ops.count > 0 &&
					ops.stack[ops.len - ops.count] != '(' &&
					priority(ops.stack[ops.len - ops.count]) >= priority(c))
				{
					output += ops.Pop();
				}
				ops.Push(c);
			}
		}

		while (ops.count > 0)
			output += ops.Pop();

		return output;
	}

	void PolskiList(const std::string& command)
	{
		for (char c : command)
		{

			if (std::isdigit(c))
			{
				Push(c - '0'); // make num
			}

			else if (c == '+' || c == '-' || c == '*' || c == '/')
			{
				if (count < 2)
				{
					std::cout << "Not enough operands for '" << c << "'\n";
					return;
				}

				T b = Pop();
				T a = Pop();
				T res{};

				switch (c)
				{
				case '+': res = a + b;
					break;
				case '-': res = a - b;
					break;
				case '*': res = a * b;
					break;
				case '/':
					if (b == 0) { std::cout << "Division by zero\n"; return; }
					res = a / b;
					break;
				}
				Push(res);
			}
		}
	}

	friend std::ostream& operator<<(std::ostream& os, const Queues& s)
	{
		os << "\n[ ";
		for (int i = s.len - s.count; i < s.len; i++)
			os << s.stack[i] << ", ";
		os << "]\n";
		return os;
	}

	~Queues()
	{
		free(stack);
	}
};
