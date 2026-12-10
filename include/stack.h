#include <cstddef>
#include <stdexcept>

template <class T>
class TStack
{
private:
  T* data;  // элементы стека
  size_t capacity; // размер выделенной памяти
  size_t count; // количество элемеетов

void grow()
{
  size_t newcapacity = capacity * 2;
  T* newdata = new T[newcapacity];
  for(size_t i = 0; i < count; i++)
    newdata[i] = data[i];
  delete[] data;
  data = newdata;
  capacity = newcapacity;
}

public:
  explicit TStack(size_t initialcapacity = 16) : data(0), capacity(initialcapacity), count(0)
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
      T* newdata = new T[other.capacity];
      for(size_t i = 0; i < other.count; i++)
        newdata[i] = other.data[i];
      delete[] data;
      data = newdata;
      capacity = other.capacity;
      count = other.count;
    }
    return *this;
  }
~TStack() { delete[] data; }

//вставка элемента
void push(const T& value)
{
  if (count == capacity)
  {
    T copy = value;
    grow();
    data[count++] = copy;
  }
  else
    data[count++] = value;
}

//извлечение элемента
T pop()
{
  if (IsEmpty())
    throw std::out_of_range("stack is empty");
  return data[--count];
}

//просмотр верхнего элемента без удаления
const T& top() const
{
  if (IsEmpty())
    throw std::out_of_range("stack is empty");
  return data[count - 1];
}

  bool IsEmpty() const { return count == 0; }
  size_t Size() const { return count; }
  void clear() { count = 0; }
};
