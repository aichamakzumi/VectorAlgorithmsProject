#include <iostream>
#include <vector>

using namespace std;

template <class Iterator, class Predicate, class T>
void ReplaceIf(Iterator first, Iterator last, Predicate pred, const T& newValue)
{
	for (Iterator it = first; it != last; ++it)
	{
		if (pred(*it))
		{
			*it = newValue;
		}
	}
}

template <class Iterator, class Predicate>
Iterator RemoveIf(Iterator first, Iterator last, Predicate pred)
{
	Iterator writeIt = first;
	for (Iterator it = first; it != last; ++it)
	{
		if (!pred(*it))
		{
			if (writeIt != it)
			{
				*writeIt = *it;
			}
			++writeIt;
		}
	}
	return writeIt;
}

template <class Iterator, class T>
Iterator Find(Iterator first, Iterator last, const T& value)
{
	for (Iterator it = first; it != last; ++it)
	{
		if (*it == value)
		{
			return it;
		}
	}
	return last;
}

int GetRandomNumber(int minVal, int maxVal)
{
	static unsigned int seed = 12345;
	seed = seed * 1103515245 + 12345;
	int value = static_cast<int>((seed / 65536) % 32768);
	return minVal + value % (maxVal - minVal + 1);
}

void FillRandomVector(vector<int>& v, int size)
{
	v.clear();
	for (int i = 0; i < size; i++)
	{
		v.push_back(GetRandomNumber(-50, 50));
	}
}

void PrintVector(const vector<int>& v, const char* title)
{
	cout << title << " (size = " << v.size() << "): ";
	for (size_t i = 0; i < v.size(); i++)
	{
		cout << v[i] << " ";
	}
	cout << endl;
}

void Task1()
{
	cout << "\n==========================================" << endl;
	cout << "Task 1: Insert 6 zeros into the middle" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial vector V");

	v.insert(v.begin() + v.size() / 2, 6, 0);
	PrintVector(v, "After insert");
}

void Task2()
{
	cout << "\n==========================================" << endl;
	cout << "Task 2: Erase second half of vector" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial vector V");

	v.erase(v.begin() + v.size() / 2, v.end());
	PrintVector(v, "After erase");
}

void Task3()
{
	cout << "\n==========================================" << endl;
	cout << "Task 3: Find maximum element" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial vector V");

	if (!v.empty())
	{
		int maxVal = v[0];
		for (size_t i = 1; i < v.size(); i++)
		{
			if (v[i] > maxVal)
			{
				maxVal = v[i];
			}
		}
		cout << "Max element: " << maxVal << endl;
	}
}

void Task4()
{
	cout << "\n==========================================" << endl;
	cout << "Task 4: Replace negatives in 1st half and positives in 2nd half" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial vector V");

	auto mid = v.begin() + v.size() / 2;
	ReplaceIf(v.begin(), mid, [](int x) { return x < 0; }, -1);
	PrintVector(v, "After 1st ReplaceIf (negatives -> -1)");

	ReplaceIf(mid, v.end(), [](int x) { return x > 0; }, 1);
	PrintVector(v, "After 2nd ReplaceIf (positives -> 1)");
}

void Task5()
{
	cout << "\n==========================================" << endl;
	cout << "Task 5: Remove even elements in 1st half" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial vector V");

	auto mid = v.begin() + v.size() / 2;
	auto newHalfEnd = RemoveIf(v.begin(), mid, [](int x) { return x % 2 == 0; });
	v.erase(newHalfEnd, mid);
	PrintVector(v, "After RemoveIf and erase");
}

void RemoveSecondZero(vector<int>& v)
{
	auto firstZero = Find(v.begin(), v.end(), 0);
	if (firstZero != v.end())
	{
		auto secondZero = Find(firstZero + 1, v.end(), 0);
		if (secondZero != v.end())
		{
			v.erase(secondZero);
		}
	}
}

void Task6()
{
	cout << "\n==========================================" << endl;
	cout << "Task 6: Erase the second zero element" << endl;
	cout << "==========================================" << endl;

	vector<int> v;
	FillRandomVector(v, 10);
	PrintVector(v, "Initial random vector V");
	RemoveSecondZero(v);
	PrintVector(v, "After RemoveSecondZero");

	vector<int> vWithZeros;
	FillRandomVector(vWithZeros, 10);
	vWithZeros[2] = 0;
	vWithZeros[5] = 0;
	vWithZeros[8] = 0;
	PrintVector(vWithZeros, "Demo random vector with zeros");
	RemoveSecondZero(vWithZeros);
	PrintVector(vWithZeros, "After RemoveSecondZero");
}

int main()
{
	Task1();
	Task2();
	Task3();
	Task4();
	Task5();
	Task6();

	return 0;
}
