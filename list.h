#ifndef LIST_H_
#define LIST_H_

#include <string>
#include <sstream>
#include <stdexcept>
#include <utility>

template <class T>
class List;

template <class T>
class Link
{
private:
    T value;
    Link<T> *next;

    Link(const T &val, Link<T> *nxt = nullptr)
        : value(val), next(nxt) {}

    friend class List<T>;
};

template <class T>
class List
{
private:
    Link<T> *head;

    void clear()
    {
        while (head != nullptr)
        {
            Link<T> *temp = head;
            head = head->next;
            delete temp;
        }
    }

public:
    List() : head(nullptr) {}

    List(const List<T> &other) : head(nullptr)
    {
        Link<T> *current = other.head;

        try
        {
            while (current != nullptr)
            {
                insertion(current->value);
                current = current->next;
            }
        }
        catch (...)
        {
            clear();
            throw;
        }
    }

    List<T> &operator=(const List<T> &other)
    {
        if (this != &other)
        {
            List<T> copy(other);
            std::swap(head, copy.head);
        }

        return *this;
    }

    ~List()
    {
        clear();
    }

    void insertion(const T &val)
    {
        Link<T> *newNode = new Link<T>(val);

        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Link<T> *current = head;

        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = newNode;
    }

    int search(const T &val) const
    {
        Link<T> *current = head;
        int index = 0;

        while (current != nullptr)
        {
            if (current->value == val)
            {
                return index;
            }

            current = current->next;
            index++;
        }

        return -1;
    }

    void update(int index, const T &val)
    {
        if (index < 0)
        {
            throw std::out_of_range("Indice fuera de rango");
        }

        Link<T> *current = head;

        for (int i = 0; i < index && current != nullptr; i++)
        {
            current = current->next;
        }

        if (current == nullptr)
        {
            throw std::out_of_range("Indice fuera de rango");
        }

        current->value = val;
    }

    void deleteAt(int index)
    {
        if (index < 0 || head == nullptr)
        {
            throw std::out_of_range("Indice fuera de rango");
        }

        if (index == 0)
        {
            Link<T> *temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Link<T> *previous = head;

        for (int i = 0; i < index - 1 && previous != nullptr; i++)
        {
            previous = previous->next;
        }

        if (previous == nullptr || previous->next == nullptr)
        {
            throw std::out_of_range("Indice fuera de rango");
        }

        Link<T> *temp = previous->next;
        previous->next = temp->next;
        delete temp;
    }

    std::string toString() const
    {
        std::stringstream aux;
        Link<T> *p = head;

        aux << "[";

        while (p != nullptr)
        {
            aux << p->value;

            if (p->next != nullptr)
            {
                aux << ", ";
            }

            p = p->next;
        }

        aux << "]";
        return aux.str();
    }
};

#endif