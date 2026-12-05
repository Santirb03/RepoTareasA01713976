
#ifndef DLIST_H_
#define DLIST_H_

#include <string>
#include <sstream>
#include <stdexcept>

template <class T>
class DList;

template <class T>
class DLink
{
private:
    T value;
    DLink<T> *previous;
    DLink<T> *next;

    DLink(T val) : value(val), previous(0), next(0) {}

    friend class DList<T>;
};

template <class T>
class DList
{
private:
    DLink<T> *head;
    DLink<T> *tail;
    int size;

public:
    DList();
    ~DList();

    DList(const DList<T> &) = delete;
    DList<T> &operator=(const DList<T> &) = delete;

    void insertion(T);
    int search(T) const;
    void update(int, T);
    void deleteAt(int);

    std::string toStringForward() const;
    std::string toStringBackward() const;
};

template <class T>
DList<T>::DList()
{
    head = 0;
    tail = 0;
    size = 0;
}

template <class T>
DList<T>::~DList()
{
    DLink<T> *p = head;

    while (p != 0)
    {
        DLink<T> *temp = p;
        p = p->next;
        delete temp;
    }

    head = 0;
    tail = 0;
    size = 0;
}

template <class T>
void DList<T>::insertion(T val)
{
    DLink<T> *nuevo = new DLink<T>(val);

    if (head == 0)
    {
        head = nuevo;
        tail = nuevo;
    }
    else
    {
        tail->next = nuevo;
        nuevo->previous = tail;
        tail = nuevo;
    }

    size++;
}

template <class T>
int DList<T>::search(T val) const
{
    DLink<T> *p = head;
    int index = 0;

    while (p != 0)
    {
        if (p->value == val)
        {
            return index;
        }

        p = p->next;
        index++;
    }

    return -1;
}

template <class T>
void DList<T>::update(int index, T val)
{
    if (index < 0 || index >= size)
    {
        throw std::out_of_range("Invalid index");
    }

    DLink<T> *p = head;

    for (int i = 0; i < index; i++)
    {
        p = p->next;
    }

    p->value = val;
}

template <class T>
void DList<T>::deleteAt(int index)
{
    if (index < 0 || index >= size)
    {
        throw std::out_of_range("Invalid index");
    }

    DLink<T> *p = head;

    for (int i = 0; i < index; i++)
    {
        p = p->next;
    }

    if (p->previous != 0)
    {
        p->previous->next = p->next;
    }
    else
    {
        head = p->next;
    }

    if (p->next != 0)
    {
        p->next->previous = p->previous;
    }
    else
    {
        tail = p->previous;
    }

    delete p;
    size--;
}

template <class T>
std::string DList<T>::toStringForward() const
{
    std::stringstream aux;
    DLink<T> *p = head;

    aux << "[";

    while (p != 0)
    {
        aux << p->value;

        if (p->next != 0)
        {
            aux << ", ";
        }

        p = p->next;
    }

    aux << "]";
    return aux.str();
}

template <class T>
std::string DList<T>::toStringBackward() const
{
    std::stringstream aux;
    DLink<T> *p = tail;

    aux << "[";

    while (p != 0)
    {
        aux << p->value;

        if (p->previous != 0)
        {
            aux << ", ";
        }

        p = p->previous;
    }

    aux << "]";
    return aux.str();
}

#endif
