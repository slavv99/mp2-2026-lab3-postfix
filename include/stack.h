#include <cstddef>
#include <stdexcept>

template <class T>
class TStack
{
private:
  T* data;  // элементы стека
  size_t capacity; // размер выделенной памяти
  size_t count; // количество элемеетов

void Grow()
{
  size_t newCapacity = capacity * 2;
  T* newData = new T[newCapacity];
  for(size_t i = 0; i < count; i++)
    newData[i] = data[i];
  delete[] data;
  data = newData;
  capacity = newCapacity;
}

public:
  explicit TStack(size_t initialCapacity = 16) : data(0), capacity(initialCapacity), count(0)
  {
    if (capacity == 0)
      throw std::invalid_argument("stack capacity must be positive");
    data = new T[capacity];
  }
  TStack(const TStack& other) : data(new T[other.capacity]), capacity(other.capacity), count(other.count)
  {
    for (size_t i = 0; i < count; i++)
      data[i] = other.data[i];
  }

  TStack& operator= (const TStack& other)
  {
    if (this != &other)
    {
      T* newData = new T[other.capacity];
      for(size_t i = 0; i < other.count; i++)
        newData[i] = other.data[i];
      delete[] data;
      data = newData;
      capacity = other.capacity;
      count = other.count;
    }
    return *this;
  }
~TStack() { delete[] data; }

//вставка элемента
void Push(const T& value)
{
  if (count == capacity)
  {
    T copy = value;
    Grow();
    data[count++] = copy;
  }
  else
    data[count++] = value;
}

//извлечение элемента
T Pop()
{
  if (IsEmpty())
    throw std::out_of_range("stack is empty");
  return data[--count];
}

//просмотр верхнего элемента без удаления
const T& Top() const
{
  if (IsEmpty())
    throw std::out_of_range("stack is empty");
  return data[count - 1];
}

  bool IsEmpty() const { return count == 0; }
  size_t Size() const { return count; }
  void Clear() { count = 0; }
};
