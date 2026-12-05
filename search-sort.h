#ifndef SORTS_H_
#define SORTS_H_

#include <vector>
using namespace std;

template <class T>
class Sorts {
private:
    void merge(vector<T>& values, int left, int middle, int right) {
        vector<T> temp;

        int i = left;
        int j = middle + 1;

        while (i <= middle && j <= right) {
            if (values[i] <= values[j]) {
                temp.push_back(values[i]);
                i++;
            } else {
                temp.push_back(values[j]);
                j++;
            }
        }

        while (i <= middle) {
            temp.push_back(values[i]);
            i++;
        }

        while (j <= right) {
            temp.push_back(values[j]);
            j++;
        }

        for (int k = 0; k < temp.size(); k++) {
            values[left + k] = temp[k];
        }
    }

    void mergeSortHelper(vector<T>& values, int left, int right) {
        if (left >= right) {
            return;
        }

        int middle = left + (right - left) / 2;

        mergeSortHelper(values, left, middle);
        mergeSortHelper(values, middle + 1, right);

        merge(values, left, middle, right);
    }

public:
    void selectionSort(vector<T>& values) {
        for (int i = 0; i < values.size() - 1; i++) {
            int smallest = i;

            for (int j = i + 1; j < values.size(); j++) {
                if (values[j] < values[smallest]) {
                    smallest = j;
                }
            }

            T temp = values[i];
            values[i] = values[smallest];
            values[smallest] = temp;
        }
    }

    void bubbleSort(vector<T>& values) {
        for (int i = 0; i < values.size() - 1; i++) {
            for (int j = 0; j < values.size() - i - 1; j++) {
                if (values[j] > values[j + 1]) {
                    T temp = values[j];
                    values[j] = values[j + 1];
                    values[j + 1] = temp;
                }
            }
        }
    }

    void mergeSort(vector<T>& values) {
        if (!values.empty()) {
            mergeSortHelper(values, 0, values.size() - 1);
        }
    }

    int sequentialSearch(const vector<T>& values, T value) {
        for (int i = 0; i < values.size(); i++) {
            if (values[i] == value) {
                return i;
            }
        }

        return -1;
    }

    int binarySearch(const vector<T>& values, T value) {
        int left = 0;
        int right = values.size() - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;

            if (values[middle] == value) {
                return middle;
            }

            if (values[middle] < value) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }

        return -1;
    }
};

#endif