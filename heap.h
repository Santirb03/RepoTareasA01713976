
#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <sstream>
#include <string>

template <class T>
class Heap
{
private:
    T *data;
    int capacity;
    int count;

    void swap(int a, int b)
    {
        T temp = data[a];
        data[a] = data[b];
        data[b] = temp;
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;

            if (data[index] < data[parent])
            {
                swap(index, parent);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < count && data[left] < data[smallest])
            {
                smallest = left;
            }

            if (right < count && data[right] < data[smallest])
            {
                smallest = right;
            }

            if (smallest != index)
            {
                swap(index, smallest);
                index = smallest;
            }
            else
            {
                break;
            }
        }
    }

public:
    Heap(int size)
    {
        capacity = size;
        count = 0;
        data = new T[capacity];
    }

    ~Heap()
    {
        delete[] data;
    }

    void push(T value)
    {
        if (count == capacity)
        {
            return;
        }

        data[count] = value;
        heapifyUp(count);
        count++;
    }

    void pop()
    {
        if (count == 0)
        {
            return;
        }

        data[0] = data[count - 1];
        count--;

        if (count > 0)
        {
            heapifyDown(0);
        }
    }

    T top() const
    {
        if (count == 0)
        {
            return T();
        }

        return data[0];
    }

    int size() const
    {
        return count;
    }

    bool empty() const
    {
        return count == 0;
    }

    std::string toString() const
    {
        std::stringstream aux;

        aux << "[";

        for (int i = 0; i < count; i++)
        {
            if (i != 0)
            {
                aux << " ";
            }

            aux << data[i];
        }

        aux << "]";

        return aux.str();
    }
};

#endif
